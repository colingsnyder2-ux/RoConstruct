local p=Instance.new("Part")
p.Parent=workspace
local pass, fail=0, {}
local ok, value=pcall(function() return p.ClassName end)
if ok and value=="Part" then pass=pass+1 else table.insert(fail,"ClassName") end
ok=pcall(function() p.Archivable=false end)
if ok and p.archivable==false and p.Archivable==false then pass=pass+1 else table.insert(fail,"Archivable") end
local result=Instance.new("StringValue")
result.Name="R1 pass="..pass.." fail="..table.concat(fail,",")
result.Parent=workspace
