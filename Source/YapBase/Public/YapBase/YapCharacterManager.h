#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "YapCharacterManager.generated.h"

class UYapCharacterAsset;
struct FYapCharacterRuntimeDefinition;

/**
 * Where characters are looked up for speech: by ID, to their definition (a character asset).
 *
 * Definitions are found among the project's character assets the first time they're asked for, or registered while
 * playing (RegisterCharacter, which also lets an ID stand for another asset, or RegisterCharacterDefinition: an NPC's).
 *
 * Actors aren't kept here: an actor says which character it is with a UYapCharacterComponent (which registers its
 * character here), and how an actor is found is the integration's (BangoYap: by its Bango entity name; FlowYap: its
 * own). The integration gives YapBase the actors with each request (FYapLineRequest::SpeakerActor).
 */
UCLASS()
class YAPBASE_API UYapCharacterManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	static UYapCharacterManager* Get(const UObject* WorldContext);

	/** The character with this ID: one registered, or else the character asset with this ID. Null if there's none. */
	UFUNCTION(BlueprintCallable, Category = "Yap|Character")
	UYapCharacterAsset* FindCharacter(FName CharacterID);

	/** FindCharacter, with an error saying why when there's none. */
	UYapCharacterAsset* LookUpCharacter(FName CharacterID, FString& OutError);

	/** Makes the ID stand for this character (its own ID if IDOverride is None), replacing what it stood for. */
	UFUNCTION(BlueprintCallable, Category = "Yap|Character")
	void RegisterCharacter(UYapCharacterAsset* Character, FName IDOverride = NAME_None);

	/** Makes the ID stand for a new character made from Definition (an NPC's; see FYapCharacterIdentity::Register). */
	UFUNCTION(BlueprintCallable, Category = "Yap|Character")
	UYapCharacterAsset* RegisterCharacterDefinition(FName CharacterID, const FYapCharacterRuntimeDefinition& Definition);

	/** Forgets a registered character. The ID then finds the character asset with that ID again, if there is one. */
	UFUNCTION(BlueprintCallable, Category = "Yap|Character")
	void UnregisterCharacter(FName CharacterID);

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	/** Registered characters. */
	UPROPERTY(Transient)
	TMap<FName, TObjectPtr<UYapCharacterAsset>> Registered;

	/** Character assets found by ID. */
	UPROPERTY(Transient)
	TMap<FName, TObjectPtr<UYapCharacterAsset>> Found;

};
