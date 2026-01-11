

#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EGamePlayAbilityInputID : uint8
{
	None,
	Confirm,
	Cancel,
	Attack,
	Ultimate,
};