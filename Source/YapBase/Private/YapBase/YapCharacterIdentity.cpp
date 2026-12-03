#include "YapBase/YapCharacterIdentity.h"

#include "YapBase/YapCharacterAsset.h"
#include "YapBase/YapCharacterManager.h"
#include "YapBase/YapCharacterRuntimeDefinition.h"

FName FYapCharacterIdentity::GetFixedID() const
{
	if (Identity_Character)
	{
		return Identity_Character->GetCharacterID();
	}
	return Identity_Name;
}

FName FYapCharacterIdentity::Register(UYapCharacterManager& Manager, const FYapCharacterRuntimeDefinition& Definition, FName FallbackID) const
{
	if (Identity_Character)
	{
		Manager.RegisterCharacter(Identity_Character);
		return Identity_Character->GetCharacterID();
	}

	const FName ID = Identity_Name.IsNone() ? FallbackID : Identity_Name;
	if (ID.IsNone())
	{
		return NAME_None;
	}
	Manager.RegisterCharacterDefinition(ID, Definition);
	return ID;
}
