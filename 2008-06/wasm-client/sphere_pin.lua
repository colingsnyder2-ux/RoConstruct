local cam = workspace.CurrentCamera cam.CameraType = Enum.CameraType.Fixed
local lighting = game:GetService('Lighting')
local b = Instance.new('Part')
b.Name = 'ShadeBall'
b.Anchored = true
b.shape = Enum.PartType.Ball
b.Size = Vector3.new(6, 6, 6)
b.BrickColor = BrickColor.new('Bright green')
b.CFrame = CFrame.new(Vector3.new(0, 150, 0))
b.Parent = workspace
while true do
  lighting:SetMinutesAfterMidnight(840)
  b.CFrame = CFrame.new(Vector3.new(0, 150, 0))
  cam.CoordinateFrame = CFrame.new(Vector3.new(0, 152, 9), Vector3.new(0, 150, 0))
  cam.Focus = CFrame.new(Vector3.new(0, 150, 0))
  wait()
end
