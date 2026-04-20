if not pyriderduck.IsCaptureLoaded():
    filename = pyriderduck.Extensions().OpenFileName("Choose a capture", "", "*.rdc")

    pyriderduck.LoadCapture(filename, riderduck.ReplayOptions(), filename, False, True)

eid = pyriderduck.CurEvent()

name = pyriderduck.GetEventBrowser().GetEventName(eid)

print(f"Currently we are at EID {eid} named: '{name}'")
if eid > 1:
    prevname = pyriderduck.GetEventBrowser().GetEventName(eid - 1)
    print(f"    > the previous event {eid-1} is named: '{prevname}'")

pipe = pyriderduck.CurPipelineState()

outputs = pipe.GetOutputTargets()

for idx, out in enumerate(outputs):
    if out.resource != riderduck.ResourceId.Null():
        name = pyriderduck.GetResourceName(out.resource)
        print(f"Output {idx} is: {name}")

depth = pipe.GetDepthTarget()

name = pyriderduck.GetResourceName(depth.resource)
print(f"Depth is: {name}")