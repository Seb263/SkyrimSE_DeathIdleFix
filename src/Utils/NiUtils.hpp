#pragma once

class NiUtils
{
public:

	static bool IsReferenceRagdollReady(RE::TESObjectREFR* ref)
	{
		if (!ref || !ref->Is3DLoaded()) return false;

		RE::NiAVObject* niAVObject = ref->Get3D();
		if (!niAVObject) return false;

		auto* hkpRigidBody = GetRigidBody(niAVObject);
		if (hkpRigidBody && hkpRigidBody->world && hkpRigidBody->motion.GetMass() > 0.0f) return true;

		return false;
	}

	static RE::hkpRigidBody* GetRigidBody(RE::NiAVObject* a_object)
	{
		if (!a_object) return nullptr;

		auto* collisionObject = a_object->GetCollisionObject();
		if (!collisionObject) return nullptr;

		auto bhkRigidBody = RE::NiPointer<RE::bhkRigidBody>(collisionObject->GetRigidBody());
		if (!bhkRigidBody || !bhkRigidBody->referencedObject) return nullptr;

		auto* hkpRigidBody = static_cast<RE::hkpRigidBody*>(bhkRigidBody->referencedObject.get());
		return hkpRigidBody;
	}

	static RE::hkpRigidBody* GetValidRagdollRigidBody(RE::Actor* actor)
	{
		if (!actor || !actor->Is3DLoaded() || !actor->IsInRagdollState()) return nullptr;

		auto* hkpRigidBody = GetRigidBody(actor->Get3D(false));
		if (hkpRigidBody && hkpRigidBody->world && hkpRigidBody->motion.GetMass() > 0.0f) return hkpRigidBody;

		return nullptr;
	}
};
