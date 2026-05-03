// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Actor.h"

#include "Camera/CameraComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"

#include "UWildfireManager.h"

#include "DroneParent.generated.h"

UCLASS()
class PCGFOREST2_API ADroneParent : public APawn
{
	GENERATED_BODY()

public:

	// Fire stencil markers
	UPROPERTY()
	TArray<AStaticMeshActor*> fire_stencil_markers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segmentation")
	UStaticMesh* fire_marker_mesh;

	// Frame saving
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DataCapture")
	int32 capture_every_n_steps = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DataCapture")
	UTextureRenderTarget2D* rgb_render_target;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Segmentation")
	USceneCaptureComponent2D* seg_cap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segmentation")
	UTextureRenderTarget2D* seg_render_target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segmentation")
	UMaterialInterface* segmentation_material;

	UPROPERTY(BlueprintReadOnly, Category = "Components")
	UCameraComponent* camera_down;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UMaterialInterface* volume_mask_base_material;

	UPROPERTY()
	UMaterialInstanceDynamic* rt_volumetric_mask_material;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PCG")
	AActor* pcg_volume_actor;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PCG")
	FVector2D normalized_pcg_position;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PCG")
	bool is_inside_pcg = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneCaptureComponent2D* down_cap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float speed = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float damping_fac = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float fixed_elevation = 2800.0f;

	// Grid patrol
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float grid_step_size = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float waypoint_reach_threshold = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float patrol_speed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	bool patrol_active = false;

	// Sets default values for this pawn's properties
	ADroneParent();

	UFUNCTION(BlueprintCallable, Category = "DataCapture")
	void SaveCurrentFrame();

	UFUNCTION(BlueprintCallable, Category = "Patrol")
	void StartGridPatrol();

	UFUNCTION(BlueprintCallable, Category = "Patrol")
	void StopPatrol();

	void SpawnFireStencilMarker(FVector location);
	void ClearFireStencilMarkers();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:

	FString session_id;

	bool is_x_moving = false;
	bool is_y_moving = false;
	float x_velocity = 0.0f;
	float y_velocity = 0.0f;

	int32 tick_counter = 0;
	int32 frame_save_index = 0;

	TArray<FVector> patrol_waypoints;
	int32 current_waypoint_index = 0;
	bool patrol_complete = false;

	void GenerateGridWaypoints();
	void TickPatrol(float DeltaTime);


	void UpdateVolumeAwareness();
	void AutoAssignPCGVolume();
	void SetTreeMeshStencilIDs();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


	void MoveAhead();
	void MoveBack();
	void MoveLeft();
	void MoveRight();
	void StopX();
	void StopY();

};
