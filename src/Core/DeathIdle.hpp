#pragma once

#include "DataHandler.hpp"
#include "SettingsIni.hpp"

#include "Utils/MiscUtils.hpp"
#include "Utils/ModUtils.hpp"
#include "Utils/NiUtils.hpp"
#include "Utils/TimeUtils.hpp"

namespace ModCore
{
	class DeathIdle
	{
	public:

		static void Process(RE::Actor* actor)
		{
			if (!actor || !actor->IsDead() || !actor->IsInRagdollState()) return;

			auto* cell = actor->GetParentCell();
			if (!cell || !cell->IsAttached()) return;

			if (!ModUtils::SendAnimationEvent(actor, "RagdollInstant")) return;

			if (SettingsIni::bGeneral_RagdollStabilization) StabilizeRagdoll(actor);

			TRACE("    -> Death Idle Fixed on actor <\"{}\" [REF:{:08X}] [BASE:{:08X}]>",
				actor->GetName(), actor->formID, actor->GetBaseObject() ? actor->GetBaseObject()->formID : 0x0);
		}

		static void Reset()
		{
			stabilizing.clear();
		}

	private:

		static void StabilizeRagdoll(RE::Actor* actor)
		{
			auto* hkpRigidBody = NiUtils::GetValidRagdollRigidBody(actor);
			if (!hkpRigidBody) return;

			const RE::FormID formID = actor->formID;
			if (!stabilizing.insert(formID).second) return;

			auto& motionState = hkpRigidBody->motion.motionState;

			const std::uint8_t originalLinear = motionState.maxLinearVelocity.value;
			const std::uint8_t originalAngular = motionState.maxAngularVelocity.value;

			motionState.maxLinearVelocity.value = kInitialLinear;
			motionState.maxAngularVelocity.value = kInitialAngular;

			constexpr auto total = kHoldDuration + kRampDuration;
			const auto actorHandle = actor->GetHandle();

			TimeUtils::DoWhileInGame([]() { return FRAME_DELAY(); }, [=](TimeUtils::CallResult result, const float progress) {
					auto* target = MiscUtils::ResolveHandle<RE::Actor>(actorHandle);
					auto* body = NiUtils::GetValidRagdollRigidBody(target);

					if (TimeUtils::IsEnd(result)) {
						stabilizing.erase(formID);
						if (body) {
							body->motion.motionState.maxLinearVelocity.value = originalLinear;
							body->motion.motionState.maxAngularVelocity.value = originalAngular;
						}
						return false;
					}

					if (!body) return false;

					const float elapsedMs = progress * static_cast<float>(total.count());
					const float ramp = std::clamp((elapsedMs - static_cast<float>(kHoldDuration.count())) / static_cast<float>(kRampDuration.count()), 0.0f, 1.0f);

					body->motion.motionState.maxLinearVelocity.value = Lerp(kInitialLinear, originalLinear, ramp);
					body->motion.motionState.maxAngularVelocity.value = Lerp(kInitialAngular, originalAngular, ramp);

					return true;
				},
			total);
		}

		static std::uint8_t Lerp(const std::uint8_t from, const std::uint8_t to, const float t)
		{
			const float value = static_cast<float>(from) + (static_cast<float>(to) - static_cast<float>(from)) * t;
			return static_cast<std::uint8_t>(std::clamp(value, 0.0f, 255.0f));
		}

		static constexpr std::uint8_t kInitialLinear = 10;
		static constexpr std::uint8_t kInitialAngular = 5;
		static constexpr std::chrono::milliseconds kHoldDuration{ 500 };
		static constexpr std::chrono::milliseconds kRampDuration{ 1500 };

		static inline std::unordered_set<RE::FormID> stabilizing;
	};
}
