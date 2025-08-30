#pragma once
#include <string>
#include <vector>

// Forward declarations (actual types come from UE4 SDK or memory offsets)
class UWorld;
class AActor;
class USkeletalMeshComponent;
struct FVector;
struct FRotator;

UWorld* GetUWorld();
std::vector<AActor*> GetAllActors(UWorld* world);
bool IsEnemy(AActor* actor);
FVector GetBoneLocation(AActor* actor, const std::string& boneName);
FVector GetCameraLocation();
void SetControlRotation(FRotator rot);
