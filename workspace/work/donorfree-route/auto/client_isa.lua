local p=Instance.new("Part")
local m=Instance.new("Model")
local pass, fail=0, {}
local function check(name, object, target, expected)
 local ok, value=pcall(function() return object:IsA(target) end)
 if ok and value==expected then pass=pass+1 else table.insert(fail,name) end
end
check("Part",p,"Part",true)
check("BasePart",p,"BasePart",true)
check("Instance",p,"Instance",true)
check("NotModel",p,"Model",false)
check("Model",m,"Model",true)
local result=Instance.new("StringValue")
result.Name="R1 pass="..pass.." fail="..table.concat(fail,",")
result.Parent=workspace
