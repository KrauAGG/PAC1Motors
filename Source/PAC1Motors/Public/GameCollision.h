#pragma once

#include "CoreMinimal.h"
#include "Components/PrimitiveComponent.h"

#define ECC_Weapon ECC_GameTraceChannel1

namespace GameCollision
{
	inline void MakePawnSensor(UPrimitiveComponent* Component)
	{
		Component->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Component->SetCollisionObjectType(ECC_WorldDynamic);
		Component->SetCollisionResponseToAllChannels(ECR_Ignore);
		Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
		Component->SetGenerateOverlapEvents(true);
	}
}