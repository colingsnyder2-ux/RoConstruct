local p=Instance.new("Part")
p.Parent=workspace
local selection=game:GetService("Selection")
local pass, fail=0, {}
local function check(name, fn)
 local ok, result=pcall(fn)
 if ok and result then pass=pass+1 else table.insert(fail,name) end
end
check("Set",function() selection:Set({p}) return selection:Get()[1]==p end)
check("Clear",function() selection:Set({}) return #selection:Get()==0 end)
check("Add",function() selection:Add({p}) return selection:Get()[1]==p end)
check("Remove",function() selection:Remove({p}) return #selection:Get()==0 end)
local result=Instance.new("StringValue")
result.Name="R1 pass="..pass.." fail="..table.concat(fail,",")
result.Parent=workspace
