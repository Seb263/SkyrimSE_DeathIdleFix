#pragma once

#include "DataHandler.hpp"
#include "SettingsIni.hpp"

#include "Core/Main.hpp"

#include "Utils/TimeUtils.hpp"

namespace Events
{
	using namespace ModData;
	using namespace ModCore;

	class Hooks
	{
	public:
		// Initialization of hooks and template functions
		static void InstallHooks()
		{
			REL::Relocation<std::uintptr_t> player_vt{ RE::PlayerCharacter::VTABLE[0] };
			_UpdatePlayer = player_vt.write_vfunc(0xAD, UpdatePlayerTemplate);
			logger::info("UpdatePlayer hooked at address: 0x{:X}", _UpdatePlayer.address());
		}

	private:

		static void UpdatePlayerTemplate(RE::PlayerCharacter* a_this, float a_delta)
		{
			_UpdatePlayer(a_this, a_delta);
			if (!a_this) return;

			Main::Update();
		}
		static inline REL::Relocation<decltype(UpdatePlayerTemplate)*> _UpdatePlayer;
	};
};
