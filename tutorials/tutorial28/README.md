# Tutorial 28
Encoding / Decoding Binary Data

The primary objective of the [CommsChampion Ecosystem](https://commschamp.github.io/) is to facilitate 
binary communication protocols. However, it can also be used for a convenient way to encode and decode
any binary data. In this tutorial the [schema](dsl/schema.xml) file doesn't define any messages or
frames. It has a primary `<bundle>` field called `B1`.

```xml
<bundle name="B1" forceGen="true">
    ...
</bundle>
```
Note the usage of the **forceGen** property to force the generation of nowhere referenced field.

When there are no messages or frames in the schema definition the generated code contains significantly fewer files.
There are no client / server related [protocol options](include/tutorial28/options) for example. 

Version **v8.1** of the [CommsDSL](https://github.com/commschamp/CommsDSL-Specification) introduced an 
ability to set **system** endian in addition to **bit** or **little**.
```xml
<schema name="tutorial28" endian="system">
```
It will result in using **little** endian encoding on the little endian systems (like `x86_64`) and
using **big** endian encoding on the big endian systems (like `PowerPC`).

Please take a look at the generated code of the [FieldBase](include/tutorial28/field/FieldBase.h) class.
```cpp
template <typename... TOpt>
using FieldBase =
    comms::Field<
        TOpt...,
        comms::option::def::SystemEndian
    >;
```
Note the usage of the **comms::option::def::SystemEndian** option.

---

**SIDE NOTE**: When **comms::option::def::SystemEndian** option is in use the 
[COMMS Library](https://github.com/commschamp/comms) allows overriding the detected 
system endian with `COMMS_FORCE_ENDIAN` definition (`-DCOMMS_FORCE_ENDIAN=Big` or `-DCOMMS_FORCE_ENDIAN=Little`).

---

Let's take a closer look at the serialization of the `B1` field on the [client side](src/ClientSession.cpp).
```cpp
void ClientSession::sendB1()
{
    ...
    tutorial28::field::B1<> b1;
    b1.field_f1().value() = 0x1234;
    b1.field_f2().setBitValue_B1(true);
    b1.field_f3().value() = "hello";

    std::vector<std::uint8_t> output(b1.length());

    auto writeIter = output.data();
    auto es = b1.write(writeIter, output.size());
    ...
}
```
Any field's interface is NON-polymorphic allowing usage of any type of iterators. In this particular case
the output buffer is created to contain the fully serialized field (length returned by the `b1.length()` invocation).

Another possible way to serialize the field could be something like:
```cpp
std::vector<std::uint8_t> output; // Not pre-allocated

auto writeIter = std::back_inserter(output);
auto es = b1.write(writeIter, output.max_size());
```

Also note that empty template parameters in the `tutorial28::field::B1<>` type means usage of the 
[default protocol options](include/tutorial28/options/DefaultOptions.h). The [server side](src/ServerSession.cpp)
on the other hand uses [data view options](include/tutorial28/options/DataViewDefaultOptions.h) for the 
decoding operation to prevent unnecessary copy of the data between buffers.
```cpp
std::size_t ServerSession::processInputImpl(const std::uint8_t* buf, std::size_t bufLen)
{
    ...
        tutorial28::field::B1<tutorial28::options::DataViewDefaultOptions> field;
        auto es = field.read(iter, remLen);
    ...
}
```

## Summary

- The [CommsChampion Ecosystem](https://commschamp.github.io/) can be used for binary data encoding / decoding, it's not
  to only communication protocols.
- To make the endian architecture dependent (or compile time customizable) use `endian="system"` property setting for the `<schema>` element.
- Remember to use `forceGen="true"` property setting for the top level field's encoding / decoding functionality of which is required.

[Read Previous Tutorial](../tutorial27) &lt;-----------------------
