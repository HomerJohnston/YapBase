#include "YapBase/YapCharacterComponent.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "YapBase/YapCharacterManager.h"

UYapCharacterComponent::UYapCharacterComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true;
}

UYapCharacterComponent* UYapCharacterComponent::FindOn(const AActor* Actor)
{
	return Actor ? Actor->FindComponentByClass<UYapCharacterComponent>() : nullptr;
}

FName UYapCharacterComponent::GetCharacterID() const
{
	const FName Fixed = Identity.GetFixedID();
	return Fixed.IsNone() ? RegisteredID : Fixed;
}

FName UYapCharacterComponent::EnsureRegistered(FName FallbackID)
{
	const FName Fixed = Identity.GetFixedID();
	const FName ID = !Fixed.IsNone() ? Fixed : (!RegisteredID.IsNone() ? RegisteredID : FallbackID);
	if (ID.IsNone() || ID == RegisteredID)
	{
		return ID;
	}

	UYapCharacterManager* Manager = UYapCharacterManager::Get(this);
	if (!Manager)
	{
		return ID;
	}

	Unregister();
	RegisteredID = Identity.Register(*Manager, CharacterDefinition, ID);
	return ID;
}

FYapCharacterComponentEvent& UYapCharacterComponent::OnInitialized()
{
	static FYapCharacterComponentEvent Event;
	return Event;
}

FYapCharacterComponentEvent& UYapCharacterComponent::OnUninitialized()
{
	static FYapCharacterComponentEvent Event;
	return Event;
}

void UYapCharacterComponent::InitializeComponent()
{
	Super::InitializeComponent();

	const UWorld* World = GetWorld();
	if (World && World->IsGameWorld())
	{
		EnsureRegistered();
		bAnnounced = true;
		OnInitialized().Broadcast(this);
	}
}

void UYapCharacterComponent::UninitializeComponent()
{
	if (bAnnounced)
	{
		bAnnounced = false;
		OnUninitialized().Broadcast(this);
	}
	Unregister();

	Super::UninitializeComponent();
}

void UYapCharacterComponent::Unregister()
{
	if (RegisteredID.IsNone())
	{
		return;
	}
	if (UYapCharacterManager* Manager = UYapCharacterManager::Get(this))
	{
		Manager->UnregisterCharacter(RegisteredID);
	}
	RegisteredID = NAME_None;
}
