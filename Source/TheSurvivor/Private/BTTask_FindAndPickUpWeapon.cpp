#include "BTTask_FindAndPickUpWeapon.h"

#include <Windows.Media.Audio.h>

#include "BehaviorTree/BlackboardComponent.h"
#include "Npc.h"
#include "NavigationSystem.h"
#include "NpcAIController.h"
#include "Weapon.h"
#include "Kismet/GameplayStatics.h"

UBTTask_FindAndPickUpWeapon::UBTTask_FindAndPickUpWeapon(const FObjectInitializer& ObjectInitializer)
{
	NodeName = "FindWeapon";
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindAndPickUpWeapon, BlackboardKey));
}

EBTNodeResult::Type UBTTask_FindAndPickUpWeapon::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EBTNodeResult::Type ReturnValue = {EBTNodeResult::Failed};
	const auto Controller{Cast<ANpcAIController>(OwnerComp.GetOwner())};
	if (!Controller) return ReturnValue;

	const auto Pawn{Cast<ANpc>(Controller->GetPawn())};
	if (!Pawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Pawnpon is not valid"));
		return ReturnValue;
	}

	const auto Weapon = UGameplayStatics::GetActorOfClass(GetWorld(), AWeapon::StaticClass());
	const auto TargetLocation = Weapon->GetActorLocation();
	UE_LOG(LogTemp,Display,TEXT("x is %f,y is %f,z is %f "),TargetLocation.X,TargetLocation.Y,TargetLocation.Z);
	if (!IsValid(Weapon))
	{
		UE_LOG(LogTemp, Error, TEXT("Weapon is not valid"));
		return ReturnValue;
	}
	
	FNavLocation NavLocation;
	// Set the location on the blackboard
	auto NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (IsValid(NavSys)&&NavSys->ProjectPointToNavigation(TargetLocation, NavLocation,Pawn->GetActorLocation()))
	{
		
		Controller->GetBlackboardComponent()->SetValueAsVector(BlackboardKey.SelectedKeyName, NavLocation.Location);
	}
	/* && NavSys->GetRandomPointInNavigableRadius(Pawn->GetActorLocation(), 1000.0f, NavLocation)#1#)
	/*
	if (IsValid(NavSys)&&NavSys->ProjectPointToNavigation() /* && NavSys->GetRandomPointInNavigableRadius(Pawn->GetActorLocation(), 1000.0f, NavLocation)#1#)
	//*&& NavSys->ProjectPointToNavigation(TargetLocation, NavLocation, FVector(1000.f, 1000.f, 100.f))#1#)
	{
		Controller->GetBlackboardComponent()->SetValueAsVector(BlackboardKey.SelectedKeyName, NavLocation.Location);
		//	TargetLocation = NavLocation.Location; // This ensures the vector sits perfectly on the NavMesh
	}
	*/

	//	OwnerComp.GetBlackboardComponent()->SetValueAsVector(GetSelectedBlackboardKey(), TargetLocation);

	// Clean exit: No FinishLatentTask needed for instant success
	FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	return EBTNodeResult::Succeeded;
}
