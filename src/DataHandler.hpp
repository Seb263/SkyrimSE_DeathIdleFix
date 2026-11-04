#pragma once

namespace ModData
{
	constexpr std::string_view MOD_NAME = "Death Idle Fix";

	inline auto lastLoadPoint = std::chrono::steady_clock::now();
	inline std::atomic<RE::FormID> previousCell = 0x0;

	struct PluginForm
	{
		std::string_view name;
		void** formPtr;
		uint32_t formID;
		std::string_view pluginName;
		bool optional = false;
	};

	// Properties storing game form references
	static inline const std::vector<PluginForm> pluginForms = {};

	inline RE::TESDataHandler* TESdataHandler;
}

//namespace ModData
//{
//	constexpr std::string_view MOD_NAME = "Death Idle Fix";
//
//	// Maintenance tuning
//	inline constexpr std::chrono::milliseconds kMaintenanceInterval{ 500 };  // how often the loaded grid is checked for newly attached cells
//	inline constexpr std::chrono::microseconds kScanBudget{ 500 };           // max main-thread time spent scanning cells per frame
//	inline constexpr float                     kMaintenanceRange = 8192.0f;  // exterior cells further than this from the player are ignored
//	inline constexpr std::chrono::minutes      kRagdollReadyTimeout{ 5 };    // a dead actor is followed until its ragdoll is ready, or its cell is unloaded
//}
