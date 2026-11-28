local function report(tag, data)
    local marker = Instance.new("StringValue")
    marker.Name = tag .. " pass=1 fail=" .. data
    marker.Parent = workspace
end
local floor = Instance.new("Part")
floor.Anchored = true floor.Size = Vector3.new(40, 1, 40) floor.Position = Vector3.new(0, 5, 0) floor.Parent = workspace
local part = Instance.new("Part")
part.Anchored = false part.Position = Vector3.new(0, 30, 0) part.Parent = workspace
local touched = false
part.Touched:connect(function() touched = true end)
report("R1", "y=" .. tostring(part.Position.y) .. ";anchored=" .. tostring(part.Anchored))
local ok, err = pcall(function() game:service("RunService"):run() end)
wait(4)
report("R2", "y=" .. tostring(part.Position.y) .. ";touched=" .. tostring(touched) .. ";run=" .. tostring(ok) .. ";err=" .. tostring(err))
