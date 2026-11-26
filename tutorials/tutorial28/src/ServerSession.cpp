#include "ServerSession.h"

#include <cassert>
#include <iterator>
#include <memory>

#include "tutorial28/field/B1.h"
#include "tutorial28/options/DataViewDefaultOptions.h"

namespace cc_tutorial
{

std::size_t ServerSession::processInputImpl(const std::uint8_t* buf, std::size_t bufLen)
{
    std::cout << "Processing input: " << std::hex;
    std::copy_n(buf, bufLen, std::ostream_iterator<unsigned>(std::cout, " "));
    std::cout << std::dec << std::endl;

    std::size_t consumed = 0U;
    while (consumed < bufLen) {
        auto begIter = buf + consumed;
        auto remLen = bufLen - consumed;
        auto iter = begIter;

        tutorial28::field::B1<tutorial28::options::DataViewDefaultOptions> field;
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

        sendOutput(begIter, consumed);
    }

    return consumed;
}

SessionPtr Session::createServer(boost_wrap::io& io)
{
    return SessionPtr(new ServerSession(io));
}

} // namespace cc_tutorial
