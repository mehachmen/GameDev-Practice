-- DashClient: the client sends only the dash intent.
-- Insert as a LocalScript named DashClient in StarterPlayer.StarterPlayerScripts.
-- This script does not move the character, change health, shop remotes, or CHECKPROGRESS.
-- Success reply: true. Reject reply: false, reason.

local Players = game:GetService("Players")
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local SoundService = game:GetService("SoundService")

local WAIT_TIMEOUT = 5
local RESPONSE_TIMEOUT = 2
local IDLE_TEXT = "Рывок (Q)"
local WAIT_TEXT = "Ожидание…"
local NO_REPLY_TEXT = "Нет ответа"
local FALLBACK_SOUND = "rbxasset://sounds/electronicpingshort.wav"

local player = Players.LocalPlayer

local function waitForChild(parent: Instance, childName: string): Instance?
	local child = parent:WaitForChild(childName, WAIT_TIMEOUT)
	if not child then
		warn("DashClient: не дождались " .. childName)
	end
	return child
end

local function ensureDashGui(playerGui: PlayerGui): (ScreenGui, TextButton, TextLabel, Frame)
	local existing = playerGui:FindFirstChild("DashGui")
	if existing then
		existing:Destroy()
	end

	local dashGui = Instance.new("ScreenGui")
	dashGui.Name = "DashGui"
	dashGui.ResetOnSpawn = false
	dashGui.IgnoreGuiInset = true
	dashGui.Parent = playerGui

	local dashFlash = Instance.new("Frame")
	dashFlash.Name = "DashFlash"
	dashFlash.BackgroundColor3 = Color3.fromRGB(90, 200, 255)
	dashFlash.BackgroundTransparency = 1
	dashFlash.BorderSizePixel = 0
	dashFlash.Size = UDim2.fromScale(1, 1)
	dashFlash.ZIndex = 1
	dashFlash.Parent = dashGui

	local dashButton = Instance.new("TextButton")
	dashButton.Name = "DashButton"
	dashButton.AnchorPoint = Vector2.new(1, 1)
	dashButton.Position = UDim2.new(1, -24, 1, -24)
	dashButton.Size = UDim2.fromOffset(168, 48)
	dashButton.BackgroundColor3 = Color3.fromRGB(28, 92, 140)
	dashButton.TextColor3 = Color3.fromRGB(255, 255, 255)
	dashButton.Font = Enum.Font.GothamBold
	dashButton.TextSize = 18
	dashButton.Text = IDLE_TEXT
	dashButton.AutoButtonColor = true
	dashButton.ZIndex = 2
	dashButton.Parent = dashGui

	local corner = Instance.new("UICorner")
	corner.CornerRadius = UDim.new(0, 8)
	corner.Parent = dashButton

	local statusLabel = Instance.new("TextLabel")
	statusLabel.Name = "StatusLabel"
	statusLabel.AnchorPoint = Vector2.new(1, 1)
	statusLabel.Position = UDim2.new(1, -24, 1, -80)
	statusLabel.Size = UDim2.fromOffset(260, 28)
	statusLabel.BackgroundTransparency = 1
	statusLabel.TextColor3 = Color3.fromRGB(255, 230, 140)
	statusLabel.Font = Enum.Font.Gotham
	statusLabel.TextSize = 16
	statusLabel.TextXAlignment = Enum.TextXAlignment.Right
	statusLabel.Text = ""
	statusLabel.ZIndex = 2
	statusLabel.Parent = dashGui

	return dashGui, dashButton, statusLabel, dashFlash
end

local function ensureDashAction(playerGui: PlayerGui, dashButton: TextButton): InputAction
	local existing = playerGui:FindFirstChild("DashPlayContext")
	if existing then
		existing:Destroy()
	end

	local playContext = Instance.new("InputContext")
	playContext.Name = "DashPlayContext"
	playContext.Enabled = true
	playContext.Parent = playerGui

	local dashAction = Instance.new("InputAction")
	dashAction.Name = "DashAction"
	dashAction.Type = Enum.InputActionType.Bool
	dashAction.Enabled = true
	dashAction.Parent = playContext

	local keyboardBinding = Instance.new("InputBinding")
	keyboardBinding.Name = "KeyboardBinding"
	keyboardBinding.KeyCode = Enum.KeyCode.Q
	keyboardBinding.Parent = dashAction

	local gamepadBinding = Instance.new("InputBinding")
	gamepadBinding.Name = "GamepadBinding"
	gamepadBinding.KeyCode = Enum.KeyCode.ButtonX
	gamepadBinding.Parent = dashAction

	-- A KeyCode binding ignores UIButton, so the on-screen button is a separate binding.
	local touchBinding = Instance.new("InputBinding")
	touchBinding.Name = "TouchBinding"
	touchBinding.UIButton = dashButton
	touchBinding.Parent = dashAction

	return dashAction
end

local function readDashSoundId(): string
	local feedbackConfigModule = ReplicatedStorage:WaitForChild("FeedbackConfig", WAIT_TIMEOUT)
	if feedbackConfigModule and feedbackConfigModule:IsA("ModuleScript") then
		local ok, config = pcall(require, feedbackConfigModule)
		if ok and typeof(config) == "table" and typeof(config.RestoreSound) == "string" then
			return config.RestoreSound
		end
	end
	return FALLBACK_SOUND
end

local function ensureDashSound(): AudioPlayer
	local folder = SoundService:FindFirstChild("DashFeedback")
	if not folder then
		folder = Instance.new("Folder")
		folder.Name = "DashFeedback"
		folder.Parent = SoundService
	end

	local existing = folder:FindFirstChild("DashSound")
	if existing and existing:IsA("AudioPlayer") then
		return existing
	end

	local dashPlayer = Instance.new("AudioPlayer")
	dashPlayer.Name = "DashSound"
	dashPlayer.Asset = readDashSoundId()
	dashPlayer.Volume = 1.1
	dashPlayer.Parent = folder

	local deviceOutput = Instance.new("AudioDeviceOutput")
	deviceOutput.Name = "DashSoundOutput"
	deviceOutput.Parent = folder

	local wire = Instance.new("Wire")
	wire.Name = "DashSoundWire"
	wire.SourceInstance = dashPlayer
	wire.TargetInstance = deviceOutput
	wire.Parent = folder

	return dashPlayer
end

local playerGui = waitForChild(player, "PlayerGui")
if not playerGui or not playerGui:IsA("PlayerGui") then
	return
end

local requestDash = waitForChild(ReplicatedStorage, "RequestDash")
if not requestDash or not requestDash:IsA("RemoteEvent") then
	warn("DashClient: RemoteEvent RequestDash не найден в ReplicatedStorage")
	return
end

local _, dashButton, statusLabel, dashFlash = ensureDashGui(playerGui)
local dashAction = ensureDashAction(playerGui, dashButton)
local dashPlayer = ensureDashSound()

local waiting = false
local requestToken = 0

local function setIdle(buttonText: string)
	waiting = false
	dashButton.Text = buttonText
	dashButton.Active = true
	dashButton.AutoButtonColor = true
end

local function playSuccessFeedback()
	dashPlayer.TimePosition = 0
	dashPlayer:Play()
	dashFlash.BackgroundTransparency = 0.62
	task.delay(0.16, function()
		if dashFlash.Parent then
			dashFlash.BackgroundTransparency = 1
		end
	end)
end

local function requestDashFromClient()
	if waiting then
		return
	end

	waiting = true
	requestToken += 1
	local thisToken = requestToken
	dashButton.Text = WAIT_TEXT
	dashButton.Active = false
	dashButton.AutoButtonColor = false
	statusLabel.Text = ""

	-- Intent only: no speed, no direction, no extra arguments.
	requestDash:FireServer()

	task.delay(RESPONSE_TIMEOUT, function()
		if waiting and requestToken == thisToken then
			setIdle(NO_REPLY_TEXT)
			statusLabel.Text = "Сервер не ответил за 2 секунды"
		end
	end)
end

local resultConnection = requestDash.OnClientEvent:Connect(function(ok: any, reason: any)
	requestToken += 1

	if ok == true then
		playSuccessFeedback()
		statusLabel.Text = ""
		setIdle(IDLE_TEXT)
		return
	end

	local rejectText = "Отказ"
	if typeof(reason) == "string" and reason ~= "" then
		rejectText = reason
	elseif typeof(ok) == "string" and ok ~= "" then
		rejectText = ok
	end

	statusLabel.Text = rejectText
	setIdle(IDLE_TEXT)
end)

local pressedConnection = dashAction.Pressed:Connect(requestDashFromClient)
-- Backup if the touch binding does not fire for this button.
local activatedConnection = dashButton.Activated:Connect(requestDashFromClient)

script.Destroying:Connect(function()
	resultConnection:Disconnect()
	pressedConnection:Disconnect()
	activatedConnection:Disconnect()
end)
