#include "ClientSession.h"

#include <cassert>
#include <iterator>

#include "comms/CompileControl.h"

#include "tutorial28/field/B1.h"

namespace cc_tutorial
{

bool ClientSession::startImpl()
{
    sendB1();
    return true;
}

std::size_t ClientSession::processInputImpl(const std::uint8_t* buf, std::size_t bufLen)
{
    std::cout << "Processing input: " << std::hex;
    std::copy_n(buf, bufLen, std::ostream_iterator<unsigned>(std::cout, " "));
    std::cout << std::dec << std::endl;

    std::size_t consumed = 0U;
    while (consumed < bufLen) {
        auto begIter = buf + consumed;
        auto remLen = bufLen - consumed;
        auto iter = begIter;

        tutorial28::field::B1<> field;
        auto es = field.read(iter, remLen);
        if (es == comms::ErrorStatus::NotEnoughData) {
            // Some more data needs to be received
            break;            
        }

        if (es != comms::ErrorStatus::Success) {
            // Something is wrong, skip one byte and try again
            ++consumed;
            continue;
        }        

        // Iterator has been advanced, updated consumed counter
        consumed += static_cast<std::size_t>(std::distance(begIter, iter));

        // Client execution is complete
        std::cout << "Received B1 back\n";
        getIo().stop();
        break;
    }

    return consumed;
}

void ClientSession::sendB1()
{
    COMMS_GNU_WARNING_PUSH
#if COMMS_IS_GCC_13_OR_ABOVE && COMMS_IS_GCC_14_OR_BELOW && defined(NDEBUG)
    // There are erroneous warnings produced by gcc-13 and gcc-14 when compiled with C++20
    // and in release mode
    COMMS_GNU_WARNING_DISABLE("-Wstringop-overflow")
#endif // #if COMMS_IS_GCC_13_OR_ABOVE && COMMS_IS_GCC_14_OR_BELOW && defined(NDEBUG)        

    tutorial28::field::B1<> b1;
    b1.field_f1().value() = 0x1234;
    b1.field_f2().setBitValue_B1(true);
    b1.field_f3().value() = "hello";
    
    std::vector<std::uint8_t> output(b1.length());

    auto writeIter = output.data();
    auto es = b1.write(writeIter, output.size());
    static_cast<void>(es);
    assert(es == comms::ErrorStatus::Success);
    auto written = static_cast<std::size_t>(std::distance(output.data(), writeIter));
    assert(written == output.size());
    sendOutput(output.data(), written);

    COMMS_GNU_WARNING_POP
}

SessionPtr Session::createClient(boost_wrap::io& io)
{
    return SessionPtr(new ClientSession(io));
}

} // namespace cc_tutorial
