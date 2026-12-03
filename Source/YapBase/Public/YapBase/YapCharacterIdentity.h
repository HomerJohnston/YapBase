#pragma once

#include "CoreMinimal.h"
#include "YapCharacterIdentity.generated.h"

class UYapCharacterAsset;
class UYapCharacterManager;
struct FYapCharacterRuntimeDefinition;

/**
 * Which character an actor is: a project character (its asset), or a custom ID (an NPC, with a runtime definition).
 *
 * Held by UYapCharacterComponent, which registers its character with the world's UYapCharacterManager (Register).
 * Neither set: the integration using the actor gives the ID (BangoYap: the actor's Bango name).
 */
USTRUCT(BlueprintType)
struct YAPBASE_API FYapCharacterIdentity
{
	GENERATED_BODY()

	friend class FPropertyCustomization_YapCharacterIdentity;

private:
	/** A project character: its asset, whose Character ID this actor goes by. */
	UPROPERTY(EditAnywhere, Category = "Default", DisplayName = "Character")
	TObjectPtr<UYapCharacterAsset> Identity_Character = nullptr;

	/** Without a Character: a custom ID (an NPC), used with the component's runtime definition. */
	UPROPERTY(EditAnywhere, Category = "Default", DisplayName = "Custom ID")
	FName Identity_Name;

public:
	/** The project character, or null. */
	UYapCharacterAsset* GetCharacter() const { return Identity_Character; }

	/** The custom ID (None with a project character, or none given). */
	FName GetCustomID() const { return Identity_Character ? NAME_None : Identity_Name; }

	/** The character ID this identity gives: the Character's, else the custom ID, else None (the integration's to give). */
	FName GetFixedID() const;

	bool HasFixedID() const { return !GetFixedID().IsNone(); }

	/**
	 * Registers the character with Manager: the project character's asset, or a character made from Definition under
	 * the custom ID (or FallbackID, without one). Returns the ID registered (None if there was nothing to register).
	 */
	FName Register(UYapCharacterManager& Manager, const FYapCharacterRuntimeDefinition& Definition, FName FallbackID = NAME_None) const;
};
