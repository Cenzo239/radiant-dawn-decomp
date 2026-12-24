// Reconstructed, file name guessed from the link order (between snd_FrameHeap and snd_FxChorus): an object whose
// own code the linker stripped, but which holds the first copy of the inline FxBase::OnChangeOutputMode that the
// vtables of the effect classes use.
#include <nw4r/snd.h>

namespace nw4r {
namespace snd {

FxBase* CreateFxBase(void* pBuffer) {
    return new (pBuffer) FxBase();
}

} // namespace snd
} // namespace nw4r
