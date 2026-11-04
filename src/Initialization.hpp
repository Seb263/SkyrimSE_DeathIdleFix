#pragma once

#include "DataHandler.hpp"
#include "Events.h"
#include "Hooks.hpp"
#include "SettingsIni.hpp"

#include "Core/Main.hpp"

namespace ModData
{
	class DataHandler
	{
	public:
		bool preLoaded = false;

		static DataHandler* GetSingleton()
		{
			static DataHandler singleton;
			return &singleton;
		}

		void PreLoadData()
		{
			if (preLoaded) return;
			preLoaded = true;

			Events::Hooks::InstallHooks();
			Events::ModEventSink::LoadEvents();
		}
	};
}
