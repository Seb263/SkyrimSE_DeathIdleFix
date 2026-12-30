#pragma once

#include <deque>

#include "DataHandler.hpp"
#include "SettingsIni.hpp"

#include "Core/DeathIdle.hpp"

#include "Utils/MiscUtils.hpp"
#include "Utils/ModUtils.hpp"
#include "Utils/TimeUtils.hpp"

namespace ModCore
{
	class Main
	{

	public:

		// New game / game loaded
		static void ResetSession()
		{
			DeathIdle::Reset();

			attachedCells.clear();
			pendingCells.clear();
			waitingActors.clear();
			nextMaintenance = {};
		}

		static void Update()
		{
			ProcessPendingCells();

			const auto now = Clock::now();
			if (now < nextMaintenance) return;

			nextMaintenance = now + kMaintenanceInterval;
			MaintainLoadedCells();
		}

		static void MaintainLoadedCells()
		{
			// The game frees cells on fast travel and load doors: a stored pointer is only compared, never read
			std::erase_if(attachedCells, [](const auto& entry) {
				auto* cell = RE::TESForm::LookupByID<RE::TESObjectCELL>(entry.first);
				return !cell || cell != entry.second || !cell->IsAttached();
			});

			auto* player = RE::PlayerCharacter::GetSingleton();
			if (!player) return;

			const float playerX = player->GetPositionX();
			const float playerY = player->GetPositionY();

			ModUtils::ProcessGridCells([&](RE::TESObjectCELL* cell) {
				if (!cell || attachedCells.contains(cell->formID) || !IsCellInRange(cell, playerX, playerY)) return;

				TRACE("    -> Cell [{:08X}] queued", cell->formID);

				attachedCells.emplace(cell->formID, cell);
				pendingCells.push_back(cell->formID);
			});
		}

		static void MaintainActor(RE::Actor* a_actor)
		{
			if (!a_actor || a_actor->IsPlayerRef()) return;

			const RE::FormID formID = a_actor->formID;
			if (!waitingActors.insert(formID).second) return;

			TimeUtils::WaitUntilRagdollReady(a_actor, [formID](RE::TESObjectREFR* objectRef, const bool result) {
				waitingActors.erase(formID);
				if (!result || !objectRef) return;

				DeathIdle::Process(objectRef->As<RE::Actor>());
			});
		}

	private:

		static void ProcessPendingCells()
		{
			if (pendingCells.empty()) return;

			const auto start = Clock::now();

			do {
				auto* cell = RE::TESForm::LookupByID<RE::TESObjectCELL>(pendingCells.front());
				pendingCells.pop_front();

				ScanCell(cell);
			} while (!pendingCells.empty() && Clock::now() - start < kScanBudget);
		}

		static void ScanCell(RE::TESObjectCELL* cell)
		{
			if (!cell || !cell->IsAttached()) return;

			TRACE("    -> Maintenance on cell [{:08X}]", cell->formID);

			deadActors.clear();
			cell->ForEachReference([](RE::TESObjectREFR* ref) -> RE::BSContainer::ForEachResult {
				auto* actor = ref ? ref->As<RE::Actor>() : nullptr;
				if (actor && actor->IsDead()) deadActors.push_back(actor->GetHandle());

				return RE::BSContainer::ForEachResult::kContinue;
			});

			for (const auto& handle : deadActors) {
				MaintainActor(MiscUtils::ResolveHandle<RE::Actor>(handle));
			}
		}

		static bool IsCellInRange(RE::TESObjectCELL* cell, const float playerX, const float playerY)
		{
			if (!cell) return false;

			if (!cell->IsExteriorCell()) return true;

			const auto* coordinates = cell->GetCoordinates();
			if (!coordinates) return true;

			const float deltaX = playerX - coordinates->worldX;
			const float deltaY = playerY - coordinates->worldY;

			return (deltaX * deltaX + deltaY * deltaY) <= (kMaintenanceRange * kMaintenanceRange);
		}

		static constexpr std::chrono::milliseconds kMaintenanceInterval{ 500 };
		static constexpr std::chrono::microseconds kScanBudget{ 500 };
		static constexpr float kMaintenanceRange = 8192.0f;

		using Clock = std::chrono::steady_clock;
		static inline Clock::time_point nextMaintenance{};

		static inline std::unordered_map<RE::FormID, const RE::TESObjectCELL*> attachedCells;
		static inline std::deque<RE::FormID> pendingCells;
		static inline std::unordered_set<RE::FormID> waitingActors;
		static inline std::vector<RE::ObjectRefHandle> deadActors;
	};
}
