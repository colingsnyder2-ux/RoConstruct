local cam = workspace.CurrentCamera cam.CameraType = Enum.CameraType.Fixed
local function hidePads(o) for _,v in ipairs(o:GetChildren()) do if v.className == 'SpawnLocation' then v.Transparency = 1 end hidePads(v) end end
while true do
  hidePads(workspace)
  local pl = game:GetService('Players').LocalPlayer
  local c = pl and pl.Character
  local t = c and c:FindFirstChild('Torso')
  if t then
    local part
    part = c:FindFirstChild('Head') if part then part.BrickColor = BrickColor.new('Bright yellow') end
    part = c:FindFirstChild('Left Arm') if part then part.BrickColor = BrickColor.new('Bright yellow') end
    part = c:FindFirstChild('Right Arm') if part then part.BrickColor = BrickColor.new('Bright yellow') end
    part = c:FindFirstChild('Torso') if part then part.BrickColor = BrickColor.new('Bright blue') end
    part = c:FindFirstChild('Left Leg') if part then part.BrickColor = BrickColor.new('Bright green') end
    part = c:FindFirstChild('Right Leg') if part then part.BrickColor = BrickColor.new('Bright green') end
    local f = t.CFrame.lookVector
    cam.CoordinateFrame = CFrame.new(t.Position + f * 7 + Vector3.new(0, -7, 0), t.Position + Vector3.new(0, 0.5, 0))
    cam.Focus = CFrame.new(t.Position)
  end
  wait()
end
