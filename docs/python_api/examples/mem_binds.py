# these imports are not strictly necessary, but are convenient
import riderduck
import qriderduck

# this is here to give autocomplete when editing the example
# in VS Code where it doesn't know about this global
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    pyriderduck = qriderduck.CaptureContext()

if not pyriderduck.IsCaptureLoaded():
    filename = pyriderduck.Extensions().OpenFileName("Choose a capture", "", "*.rdc")

    pyriderduck.LoadCapture(filename, riderduck.ReplayOptions(), filename, False, True)

mems = {}

for t in pyriderduck.GetTextures():
    if t.memory == riderduck.ResourceId():
        continue

    entry = (
        t.memoryOffset,
        t.memoryOffset + t.byteSize,
        f"[Texture] {pyriderduck.GetResourceName(t.resourceId)}",
    )

    if t.memory not in mems:
        mems[t.memory] = []

    mems[t.memory].append(entry)

for b in pyriderduck.GetBuffers():
    if b.memory == riderduck.ResourceId():
        continue

    entry = (
        b.memoryOffset,
        b.memoryOffset + b.length,
        f"[Buffer]  {pyriderduck.GetResourceName(b.resourceId)}",
    )

    if b.memory not in mems:
        mems[b.memory] = []

    mems[b.memory].append(entry)

for m in mems:
    binds = mems[m]

    for idx, bind1 in enumerate(binds):
        for bind2 in binds[idx + 1 :]:
            if bind1[0] < bind2[0] and bind1[1] > bind2[0]:
                print(f"In memory {pyriderduck.GetResourceName(m)} overlap:")
                print(f"    {bind1[0]:08x} - {bind1[1]:08x}: {bind1[2]} ")
                print(f"    {bind2[0]:08x} - {bind2[1]:08x}: {bind2[2]}")
