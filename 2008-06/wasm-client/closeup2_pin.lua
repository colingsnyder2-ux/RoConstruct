local cam = workspace.CurrentCamera cam.CameraType = Enum.CameraType.Fixed
local lighting = game:GetService('Lighting')
local home = CFrame.new(0, 40, 0)
local rest = {Head = Vector3.new(0, 1.5, 0), ['Left Arm'] = Vector3.new(-1.5, 0, 0), ['Right Arm'] = Vector3.new(1.5, 0, 0), ['Left Leg'] = Vector3.new(-0.5, -2, 0), ['Right Leg'] = Vector3.new(0.5, -2, 0)}
local cols = {Head = 'Bright yellow', ['Left Arm'] = 'Bright yellow', ['Right Arm'] = 'Bright yellow', Torso = 'Bright blue', ['Left Leg'] = 'Bright green', ['Right Leg'] = 'Bright green'}
while true do
  lighting:SetMinutesAfterMidnight(840)
  local pl = game:GetService('Players').LocalPlayer
  local c = pl and pl.Character
  local t = c and c:FindFirstChild('Torso')
  if t then
    local a = c:FindFirstChild('Animate')
    if a then a.Disabled = true end
    for n, col in pairs(cols) do
      local o = c:FindFirstChild(n)
      if o then o.Anchored = true o.BrickColor = BrickColor.new(col) end
    end
    t.CFrame = home
    for n, off in pairs(rest) do
      local p = c:FindFirstChild(n)
      if p then p.CFrame = home * CFrame.new(off) end
    end
    local f = home.lookVector
    cam.CoordinateFrame = CFrame.new(home.p + f * 8 + Vector3.new(0, 5.5, 0), home.p + Vector3.new(0, 1.5, 0))
    cam.Focus = CFrame.new(home.p)
  end
  wait()
end
