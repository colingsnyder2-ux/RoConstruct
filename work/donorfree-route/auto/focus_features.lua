local failures, passes = {}, 0
local function check(name, fn)
    local ok, value = pcall(fn)
    if ok and value ~= false then
        passes = passes + 1
    else
        table.insert(failures, name .. ":" .. tostring(value):gsub(",", ";"))
    end
end
local localScript
check("local_new", function() localScript = Instance.new("LocalScript") return localScript ~= nil end)
check("local_class", function() assert(localScript.className == "LocalScript", "actual=" .. tostring(localScript.className)) end)
check("local_parent", function() localScript.Parent = workspace return localScript.Parent == workspace end)
check("local_remove", function() localScript:Remove() end)
local p
check("part_new", function() p = Instance.new("Part") end)
check("part_name", function() p.Name = "TestPart" return p.Name == "TestPart" end)
check("part_size", function() p.Size = Vector3.new(4, 1, 2) return p.Size.x == 4 end)
check("part_pos", function() p.Position = Vector3.new(0, 30, 0) return p.Position.y == 30 end)
check("part_anchor", function() p.Anchored = false return p.Anchored == false end)
check("part_color", function() p.BrickColor = BrickColor.new("Bright red") return p.BrickColor == BrickColor.new("Bright red") end)
check("part_parent", function() p.Parent = workspace return p.Parent == workspace end)
check("part_find", function() return workspace:FindFirstChild("TestPart") == p end)
check("part_clone", function() local c = p:Clone() c.Parent = workspace return c ~= p end)
local v = Instance.new("StringValue") v.Name = "R1 pass=" .. passes .. " fail=" .. table.concat(failures, ",") v.Parent = workspace
