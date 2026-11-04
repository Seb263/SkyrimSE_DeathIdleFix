#pragma once

#include "DataHandler.hpp"
#include "SettingsIni.hpp"

class ModUtils
{
public:

	static void ProcessGridCells(const std::function<void(RE::TESObjectCELL*)>& processCell)
	{
		auto* tes = RE::TES::GetSingleton();
		if (!tes) return;

		if (auto* cell = tes->interiorCell; cell && cell->IsAttached()) {
			processCell(cell);
		} else {
			if (const auto gridLength = tes->gridCells ? tes->gridCells->length : 0; gridLength > 0) {
				for (std::uint32_t x = 0; x < gridLength; ++x) {
					for (std::uint32_t y = 0; y < gridLength; ++y) {
						auto* cell = tes->gridCells->GetCell(x, y);
						if (!cell || !cell->IsAttached()) continue;

						processCell(cell);
					}
				}
			}
		}
	}

	static bool SendAnimationEvent(RE::Actor* a_actor, const char* AnimationString)
	{
		if (!a_actor) return false;

		return static_cast<RE::IAnimationGraphManagerHolder*>(a_actor)->NotifyAnimationGraph(AnimationString);
	}
};
