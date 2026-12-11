"""Compare safely caught API errors on original and rebuilt clients."""
import json
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import scripttest
scripttest.ieclean.clean=lambda *args: None
cases={
 'ClassName':'local p=Instance.new("Part") local ok=pcall(function() return p.ClassName end)',
 'IsA':'local p=Instance.new("Part") local ok=pcall(function() return p:IsA("Part") end)',
 'Destroy':'local p=Instance.new("Part") p.Parent=workspace local ok=pcall(function() p:Destroy() end)',
 'Archivable':'local p=Instance.new("Part") p.Parent=workspace local ok=pcall(function() p.Archivable=false end)',
 'lower_archivable':'local p=Instance.new("Part") p.Parent=workspace local ok=pcall(function() p.archivable=false end)',
 'Ball':'local p=Instance.new("Part") p.Parent=workspace local ok=pcall(function() p.Shape=Enum.PartType.Ball end)',
 'wrong_property':'local p=Instance.new("Part") p.Parent=workspace local ok=pcall(function() return p.Source end)',
 'SelectionBox':'local ok,obj=pcall(function() return Instance.new("SelectionBox") end)',
}
name=sys.argv[2]
code=cases[name]+' local v=Instance.new("StringValue") v.Name="R1 pass=1 fail="..(ok and "ok" or "error") v.Parent=workspace'
result=scripttest.run(sys.argv[1],code,wait=18)
print(name,Path(sys.argv[1]).name,json.dumps(result),flush=True)
