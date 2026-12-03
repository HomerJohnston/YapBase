#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "YapBase/YapCharacterIdentity.h"
#include "YapBase/YapCharacterRuntimeDefinition.h"
#include "YapCharacterComponent.generated.h"

class UYapCharacterAsset;
class UYapCharacterComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FYapCharacterComponentEvent, UYapCharacterComponent* /*Component*/);

/**
 * Says which Yap character its actor is: the actor → character half of placing characters in a world.
 *
 * YapBase doesn't find actors: an integration does, in its own way (BangoYap: the actor's Bango entity name; FlowYap:
 * its own), then asks the actor's Yap Character component which character it is, and passes the actor to YapBase with
 * the request (FYapLineRequest::SpeakerActor). Integrations learn of components as they come and go through
 * OnInitialized and OnUninitialized (BangoYap registers each one's character ID as an entity name, so it's @HoJo).
 *
 * - Identity: a project character (its asset), or a custom ID with a Character Definition (an NPC). Neither: the
 *   integration gives the ID when it first uses the actor (EnsureRegistered's FallbackID; BangoYap: its Bango name).
 * - The character (its asset, or one made from the Character Definition) is registered with the world's character
 *   manager as the component is initialized for play (before any BeginPlay), and unregistered as it goes.
 */
UCLASS(ClassGroup = (Yap), meta = (BlueprintSpawnableComponent, DisplayName = "Yap Character"), HideCategories = ("Sockets", "ComponentTick", "Cooking", "Events", "Asset UserData", "Navigation", "Activation", "Collision", "Replication"))
class YAPBASE_API UYapCharacterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UYapCharacterComponent();

	/** Which character this actor is: a project character, or a custom ID. Neither: the integration gives its ID. */
	UPROPERTY(EditAnywhere, Category = "Yap Character")
	FYapCharacterIdentity Identity;

	/** Without a project character (ignored with one): the name, portrait and color used when it speaks (an NPC). */
	UPROPERTY(EditAnywhere, Category = "Yap Character")
	FYapCharacterRuntimeDefinition CharacterDefinition;

	/** The actor's Yap Character component, or null. */
	static UYapCharacterComponent* FindOn(const AActor* Actor);

	/** The character's ID: the identity's (project character or custom ID), else the one it was registered under. None: none yet. */
	UFUNCTION(BlueprintPure, Category = "Yap|Character")
	FName GetCharacterID() const;

	/** The project character, or null (an NPC). */
	UFUNCTION(BlueprintPure, Category = "Yap|Character")
	UYapCharacterAsset* GetCharacterAsset() const { return Identity.GetCharacter(); }

	/**
	 * Registers the character with the world's character manager if it isn't yet, and returns its ID: the identity's,
	 * else FallbackID (an integration's name for an actor whose identity gives none). None: it has no ID.
	 */
	FName EnsureRegistered(FName FallbackID = NAME_None);

	/** Every Yap Character component, as it's initialized in a game world (after its character is registered). */
	static FYapCharacterComponentEvent& OnInitialized();

	/** Every Yap Character component, as it's uninitialized in a game world (before its character is unregistered). */
	static FYapCharacterComponentEvent& OnUninitialized();

protected:
	virtual void InitializeComponent() override;
	virtual void UninitializeComponent() override;

private:
	void Unregister();

	/** The ID the character was registered under (None: not registered). */
	FName RegisteredID;

	/** InitializeComponent broadcast OnInitialized, so UninitializeComponent broadcasts OnUninitialized. */
	bool bAnnounced = false;
};
