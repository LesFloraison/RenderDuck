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

highestArea = 0
largest = None
for tex in pyriderduck.GetTextures():
    name = pyriderduck.GetResourceName(tex.resourceId)
    print(f"{name} is {tex.width} x {tex.height}")
    area = tex.width * tex.height
    if area > highestArea:
        highestArea = area
        largest = tex

if largest is not None:
    name = pyriderduck.GetResourceName(largest.resourceId)
    print(f"\n+++ Largest texture is {name}")

    # open largest texture (by area) in texture viewer, and focus
    pyriderduck.ShowTextureViewer()
    pyriderduck.GetTextureViewer().ViewTexture(
        largest.resourceId, riderduck.CompType.Typeless, True
    )

    # Get access to a controller to get the texture saving API access.
    # We use the blocking controller for simplicity, but a better option
    # might be to invoke onto the replay thread with
    # pyriderduck.Replay().AsyncInvoke()
    controller = pyriderduck.GetBlockingController()

    filename = pyriderduck.Extensions().SaveFileName(
        "Choose where to save JPG/PNG/DDS texture files", "", "*.jpg"
    )

    filename = filename.replace(".jpg", "")

    texsave = riderduck.TextureSave()
    texsave.resourceId = largest.resourceId

    # Blend alpha to a checkerboard pattern for formats without alpha support
    texsave.alpha = riderduck.AlphaMapping.BlendToCheckerboard

    # Most formats can only display a single image per file, so we select the
    # first mip and first slice
    texsave.mip = 0
    texsave.slice.sliceIndex = 0

    texsave.destType = riderduck.FileType.JPG
    controller.SaveTexture(texsave, filename + ".jpg")

    # For formats with an alpha channel, preserve it
    texsave.alpha = riderduck.AlphaMapping.Preserve

    texsave.destType = riderduck.FileType.PNG
    controller.SaveTexture(texsave, filename + ".png")

    # DDS textures can save multiple mips and array slices, so instead
    # of the default behaviour of saving mip 0 and slice 0, we set -1
    # which saves *all* mips and slices
    texsave.mip = -1
    texsave.slice.sliceIndex = -1

    texsave.destType = riderduck.FileType.DDS
    controller.SaveTexture(texsave, filename + ".dds")
