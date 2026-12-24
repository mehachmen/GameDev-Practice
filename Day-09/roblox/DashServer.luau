-- DashServer: only the server checks the dash request and moves the character.
-- Insert as a Script named DashServer in ServerScriptService.
-- RequestDash must live in ReplicatedStorage. DashConfig must live in ServerStorage.

local Players = game:GetService("Players")
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local ServerStorage = game:GetService("ServerStorage")

local lastDash: { [number]: number } = {}

local function getOrCreateRemote(): RemoteEvent
	local existing = ReplicatedStorage:FindFirstChild("RequestDash")
	if existing and existing:IsA("RemoteEvent") then
		return existing
	end
	if existing then
		existing:Destroy()
	end

	local remote = Instance.new("RemoteEvent")
	remote.Name = "RequestDash"
	remote.Parent = ReplicatedStorage
	return remote
end

local function readConfig()
	local module = ServerStorage:FindFirstChild("DashConfig")
	if module and module:IsA("ModuleScript") then
		local ok, config = pcall(require, module)
		if ok and typeof(config) == "table" then
			return {
				COOLDOWN = tonumber(config.COOLDOWN) or 1.25,
				SPEED = tonumber(config.SPEED) or 64,
				DURATION = tonumber(config.DURATION) or 0.18,
				MAX_FORCE = tonumber(config.MAX_FORCE) or 90000,
			}
		end
	end

	return {
		COOLDOWN = 1.25,
		SPEED = 64,
		DURATION = 0.18,
		MAX_FORCE = 90000,
	}
end

local config = readConfig()
local requestDash = getOrCreateRemote()

local function reject(player: Player, reason: string)
	print(string.format("[DashServer] reject %s (%d): %s", player.Name, player.UserId, reason))
	requestDash:FireClient(player, false, reason)
end

local function isOnGround(humanoid: Humanoid): boolean
	return humanoid.FloorMaterial ~= Enum.Material.Air
end

local function applyDash(character: Model, root: BasePart)
	local look = root.CFrame.LookVector
	local flat = Vector3.new(look.X, 0, look.Z)
	if flat.Magnitude < 0.05 then
		return false
	end

	local direction = flat.Unit
	local attachment = root:FindFirstChild("DashAttachment")
	if not attachment then
		attachment = Instance.new("Attachment")
		attachment.Name = "DashAttachment"
		attachment.Parent = root
	end

	local velocity = Instance.new("LinearVelocity")
	velocity.Name = "DashVelocity"
	velocity.Attachment0 = attachment
	velocity.RelativeTo = Enum.ActuatorRelativeTo.World
	velocity.VelocityConstraintMode = Enum.VelocityConstraintMode.Vector
	velocity.VectorVelocity = direction * config.SPEED
	velocity.ForceLimitsEnabled = true
	velocity.ForceLimitMode = Enum.ForceLimitMode.Magnitude
	velocity.MaxForce = config.MAX_FORCE
	velocity.Parent = root

	task.delay(config.DURATION, function()
		if velocity.Parent then
			velocity:Destroy()
		end
	end)

	return true
end

requestDash.OnServerEvent:Connect(function(player: Player, ...: any)
	local extra = table.pack(...)
	if extra.n > 0 then
		reject(player, "лишний аргумент")
		return
	end

	local character = player.Character
	if not character then
		reject(player, "нет персонажа")
		return
	end

	local humanoid = character:FindFirstChildOfClass("Humanoid")
	local root = character:FindFirstChild("HumanoidRootPart")
	if not humanoid or not root or not root:IsA("BasePart") then
		reject(player, "нет Humanoid или HumanoidRootPart")
		return
	end

	if humanoid.Health <= 0 then
		reject(player, "здоровье равно нулю")
		return
	end

	if not isOnGround(humanoid) then
		reject(player, "дэш только на земле")
		return
	end

	local now = os.clock()
	local previous = lastDash[player.UserId]
	if previous and now - previous < config.COOLDOWN then
		reject(player, "кулдаун ещё не прошёл")
		return
	end

	if not applyDash(character, root) then
		reject(player, "нет направления")
		return
	end

	lastDash[player.UserId] = now
	print(string.format("[DashServer] dash %s (%d)", player.Name, player.UserId))
	requestDash:FireClient(player, true)
end)

Players.PlayerRemoving:Connect(function(player: Player)
	lastDash[player.UserId] = nil
end)

print("[DashServer] ready, cooldown " .. tostring(config.COOLDOWN))
