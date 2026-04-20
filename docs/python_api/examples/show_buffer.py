import struct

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

mybuf = riderduck.ResourceId.Null()

for buf in pyriderduck.GetBuffers():
    print(f"buf {buf.resourceId} is {pyriderduck.GetResourceName(buf.resourceId)}")

    mybuf = buf.resourceId

    # here put your actual selection criteria - i.e. look for a particular name
    if "Vertex" in pyriderduck.GetResourceName(buf.resourceId):
        break

print(f"selected {pyriderduck.GetResourceName(mybuf)}")

formatter = """
float3 pos;
half norms[6];
uint flags;
"""

if mybuf != riderduck.ResourceId.Null():
    # Open a new buffer viewer for this buffer, with the given format
    bufview = pyriderduck.ViewBuffer(0, 0, mybuf, formatter)

    # Show the buffer viewer on the main tool area
    pyriderduck.AddDockWindow(
        bufview.Widget(), qriderduck.DockReference.MainToolArea, None
    )

    # Get access to a controller to get the buffer data.
    # We use the blocking controller for simplicity, but a better option
    # might be to invoke onto the replay thread with
    # pyriderduck.Replay().AsyncInvoke()
    controller = pyriderduck.GetBlockingController()

    data_bytes = controller.GetBufferData(mybuf, 0, 8)

    data_decoded = struct.unpack_from("8B", data_bytes)

    print(f"The first 8 bytes of the buffer are: {data_decoded}")
