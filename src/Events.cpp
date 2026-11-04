#include "Events.h"

namespace Events
{
	RE::BSEventNotifyControl ModEventSink::ProcessEvent(const RE::TESLoadGameEvent* event, RE::BSTEventSource<RE::TESLoadGameEvent>*)
	{
		ModData::lastLoadPoint = std::chrono::steady_clock::now();

		ModCore::Main::ResetSession();

		return continueEvent;
	}
}
