// Reconstructed, file name guessed from the link order (between snd_Lfo and snd_MmlParser): an object whose own
// code the linker stripped, but which holds the first copies of SeqPlayer's inline virtual functions and of their
// thunks, so SeqPlayer's vtable points here.
#include <nw4r/snd.h>

namespace nw4r {
namespace snd {
namespace detail {

class MidiSeqPlayer : public SeqPlayer {
public:
    virtual ~MidiSeqPlayer();
    virtual void ChannelCallback(Channel* pChannel); // SeqPlayer's own copy sits in snd_SeqPlayer.cpp
};

MidiSeqPlayer::~MidiSeqPlayer() {}

void MidiSeqPlayer::ChannelCallback(Channel* pChannel) {
#pragma unused(pChannel)
}

} // namespace detail
} // namespace snd
} // namespace nw4r
