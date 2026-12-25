// Registers the native functions that every script can call: actors, movement, sound, lights, lists, maths, saved data.
#define OWNS_80093D68
#include "game/functions.h"

extern "C" {
void CheckActorValid(ts_Actor* ts, int thread);
void GetEnvActorPosition(ts_Actor* ts, int thread);
void Device__GetID(ts_Actor* ts, int thread);
void Sound__Play2DSfx(ts_Actor* ts, int thread);
void Sound__Play2DSfxLoop(ts_Actor* ts, int thread);
void Sound__Play3DSfx(ts_Actor* ts, int thread);
void Sound__Play3DSfxExclusive(ts_Actor* ts, int thread);
void Sound__Play3DSfxLoop(ts_Actor* ts, int thread);
void Sound__PlayVoiceOver(ts_Actor* ts, int thread);
void Sound__PlayVoiceOverFlags(ts_Actor* ts, int thread);
void Sound__KillVoiceOver();
void Sound__IsVoiceOverPlaying(ts_Actor* ts, int thread);
void Sound__Kill2DSfxLoop(ts_Actor* ts, int thread);
void Sound__Kill3DSfxLoop(ts_Actor* ts, int thread);
void Sound__ChangePitch(ts_Actor* ts, int thread);
void Sound__ChangeVolume(ts_Actor* ts, int thread);
void Launch__AvatarTarget(ts_Actor* ts, int thread);
void PreloadFile(ts_Actor* ts, int thread);
}

// The scripts know a function by the name it has here. The last argument, passed on to the function, is always 0.
#define NATIVE(function) ts_RegisterNative((void*)function, #function, 0)

// Called once at startup, just before Script__RegisterGameNatives registers the rest. Mover__SetGravity is registered twice.
extern "C" void Script__RegisterCommonNatives()
{
    // Actors
    NATIVE(Actor__GetPointer);
    NATIVE(Actor__GetVarPointer);
    NATIVE(Actor__GetPosition);
    NATIVE(Actor__GetPositionNoDist);
    NATIVE(Actor__LoadMotion);
    NATIVE(Actor__LoadAnimScript);
    NATIVE(Actor__SetAnimationRate);
    NATIVE(Actor__SetBlendRatio);
    NATIVE(Actor__StartAnimation);
    NATIVE(Actor__StartSecondaryAnimation);
    NATIVE(Actor__ForceAnimation);
    NATIVE(Actor__ForceSecondaryAnimation);

    NATIVE(Actor__SetLightColorSource);
    NATIVE(Actor__OtherSetLightColorSource);
    NATIVE(Actor__SetLightColorFloor);
    NATIVE(Actor__SetBaseAmbientLight);
    NATIVE(Actor__SetLightColor);
    NATIVE(Actor__Hide);
    NATIVE(Actor__IsHidden);
    NATIVE(Actor__IsHiddenActor);
    NATIVE(Actor__ToProtagonistCast);
    NATIVE(Actor__ToNonProtagonistCast);

    NATIVE(Actor__FindGroundXYZ);
    NATIVE(Actor__ParticleEffectPos);
    NATIVE(Actor__ParticleEffectWorldPos);
    NATIVE(Actor__ParticleEffect);
    NATIVE(Actor__ParticleEffectVel);
    NATIVE(Actor__RandomParticleEffect);
    NATIVE(Actor__ParticleEmitterPos);
    NATIVE(Actor__ParticleEmitterWorldPos);
    NATIVE(Actor__ParticleEmitter);
    NATIVE(Actor__SetParticleEmitterWorldPos);
    NATIVE(Actor__ParticleEmitterMov);
    NATIVE(Actor__ActivateParticleEmitter);
    NATIVE(Actor__SetParticleEmitterEjectVel);
    NATIVE(Actor__KillParticleEmitter);
    NATIVE(Actor__KillOwnedParticle);

    NATIVE(Actor__SetBoneScale);
    NATIVE(Actor__ShowBone);
    NATIVE(Actor__ShowBoneForActor);
    NATIVE(Actor__MarkActorForDeath);
    NATIVE(Actor__MarkActorForDeathDelay);
    NATIVE(Actor__RegisterActorToSendDeathEvent);
    NATIVE(Actor__SetActorCategory);
    NATIVE(Actor__ClearActorCategory);

    NATIVE(Actor__CreateSwoosh);
    NATIVE(Actor__CreateSwooshFromRecord);
    NATIVE(Actor__ActivateSwoosh);
    NATIVE(Actor__DeactivateSwoosh);
    NATIVE(Actor__KillSwoosh);
    NATIVE(Actor__ControlSwooshConstantAlpha);
    NATIVE(Actor__SwooshBoneVertical);

    NATIVE(Actor__IsOnSurfaceType);
    NATIVE(Actor__GetNearestNamedPoint);
    NATIVE(Actor__GetDistanceToOtherActor);
    NATIVE(Actor__GetXZDistanceToOtherActor);
    NATIVE(Actor__RestoreScriptOnLoadGame);
    NATIVE(Actor__LoadModelGeometry);
    NATIVE(Actor__SwitchModelGeometry);
    NATIVE(Actor__DirectionalAttachActor);
    NATIVE(Actor__DetatchActor);
    NATIVE(Actor__UVTextureScroll);
    NATIVE(Actor__UVTextureScrollActor);
    NATIVE(Actor__RotateVelTextureScrollActor);

    NATIVE(Actor__Holographic);
    NATIVE(Actor__SetAnimScriptVar);
    NATIVE(Actor__ActorSetAnimScriptVar);
    NATIVE(Actor__ActorSetAnimScriptVarFloat);
    NATIVE(Actor__ActorGetAnimScriptVarInt);
    NATIVE(Actor__ActorGetAnimScriptVarFloat);
    NATIVE(Actor__GetBonePosition);
    NATIVE(Actor__SetAlpha);
    NATIVE(Actor__MoveToWorldVisRegion);
    NATIVE(Actor__SetInstanceU16Flags);
    NATIVE(Actor__ClearInstanceU16Flags);
    NATIVE(Actor__SetPos);
    NATIVE(Actor__GetForwardVector);
    NATIVE(Actor__GetForwardVectorActor);
    NATIVE(Actor__GetWorldPosFromLocalPos);
    NATIVE(Actor__EnablePointLighting);
    NATIVE(Actor__EnableChains);
    NATIVE(Actor__DisableChains);
    NATIVE(Actor__ResetChains);

    // Placed objects (CSimple)
    NATIVE(Simple__Hide);
    NATIVE(Simple__SetPos);
    NATIVE(Simple__SetVelocity);
    NATIVE(Simple__SetRot);
    NATIVE(Simple__GetRot);
    NATIVE(Simple__SetRotVel);
    NATIVE(Simple__GetRotVel);
    NATIVE(Simple__GetOBBXSize);
    NATIVE(Simple__GetOBBYSize);
    NATIVE(Simple__GetOBBZSize);
    NATIVE(Simple__ResetOBBYCenter);
    NATIVE(Simple__SetOBBXSize);
    NATIVE(Simple__SetOBBYSize);
    NATIVE(Simple__SetOBBZSize);
    NATIVE(Simple__MoveOBB);
    NATIVE(Simple__SetOBBCenter);

    NATIVE(Simple__GetVectorAwayFromTarget);
    NATIVE(Simple__YRotateToFaceTarget);
    NATIVE(Simple__YRotateToFaceAwayFromTarget);
    NATIVE(Simple__YRotateToFaceTargetRotVel);
    NATIVE(Simple__RotateToXAngle);
    NATIVE(Simple__RotateToXAngleRotVel);
    NATIVE(Simple__RotateToXAngleActor);
    NATIVE(Simple__RotateToYAngle);
    NATIVE(Simple__RotateToYAngleRelative);
    NATIVE(Simple__RotateToYAngleRotVel);
    NATIVE(Simple__RotateToYAngleActor);
    NATIVE(Simple__RotateToZAngle);
    NATIVE(Simple__RotateToZAngleRotVel);
    NATIVE(Simple__RotateToZAngleActor);
    NATIVE(Simple__RotatingToAngle);
    NATIVE(Simple__RotatingToXAngle);
    NATIVE(Simple__RotatingToYAngle);
    NATIVE(Simple__RotatingToZAngle);
    NATIVE(Simple__ClearRotateToAngle);

    NATIVE(Simple__IgnoreActorForCollision);
    NATIVE(Simple__GetDistanceSquaredToTarget);
    NATIVE(Simple__GetXZDistanceSquaredToTarget);
    NATIVE(Simple__GetXZDistanceToTarget);
    NATIVE(Simple__SetCarrierDelta);
    NATIVE(Simple__ClearCarrier);
    NATIVE(Simple__SetCarrierOrientToBone);
    NATIVE(Simple__ClearCarrierOrientToBone);
    NATIVE(Simple__ActorAlignToCarrier);
    NATIVE(Simple__ActorDestroyShadow);
    NATIVE(Simple__GetDeltaYAngle);

    NATIVE(Simple__SetActiveLOD);
    NATIVE(Simple__GetCurrentLOD);
    NATIVE(Simple__AddShadow);
    NATIVE(Simple__HideShadow);
    NATIVE(Simple__SetShadowAlpha);
    NATIVE(Simple__ShadowAlphaToTarget);
    NATIVE(Simple__SetSurfaceType);
    NATIVE(Simple__SetScale);
    NATIVE(Simple__GetScale);
    NATIVE(Simple__SetSourceScale);
    NATIVE(Simple__ScaleToTarget);
    NATIVE(Simple__SetAlpha);
    NATIVE(Simple__AlphaToTarget);

    NATIVE(Simple__GetProtagonistOn);
    NATIVE(Simple__ForceFirstFrame);
    NATIVE(Simple__SyncAnim);
    NATIVE(Simple__SetAndLockEnvActive);
    NATIVE(Simple__UnlockEnvActive);
    NATIVE(Simple__SetSkipScatterUpdate);
    NATIVE(Simple__SetOBBInWorldLocked);
    NATIVE(Simple__SetAlwaysOnStage);
    NATIVE(Simple__AIScriptRun);
    NATIVE(Simple__AIScriptSetInt);
    NATIVE(Simple__AIScriptSetFloat);
    NATIVE(Simple__AIScriptSetString);
    NATIVE(Simple__AIScriptGetInt);
    NATIVE(Simple__AIScriptGetFloat);
    NATIVE(Simple__SetCollisionParticipating);
    NATIVE(Simple__DestroyUponTaksDeath);
    NATIVE(Simple__ForceSaveStateOther);
    NATIVE(Simple__SetSaveGameSaveState);
    NATIVE(Simple__SetSaveGameRespawnState);
    NATIVE(Simple__SetSaveGameNoState);
    NATIVE(Simple__SetSaveGameSaveAndRespawn);
    NATIVE(Simple__IsEnvActive);

    // Moving objects (CFloater, CMover)
    NATIVE(Floater__SetSpeed);
    NATIVE(Floater__SetTurningGeesMaximum);
    NATIVE(Floater__GetSpeed);
    NATIVE(Floater__SetVel);
    NATIVE(Floater__AddVel);
    NATIVE(Floater__SetRelativeVel);
    NATIVE(Floater__MoveToPos);
    NATIVE(Floater__MoveToYPos);
    NATIVE(Floater__MoveToPosSeconds);
    NATIVE(Floater__MoveToSmoothSeconds);
    NATIVE(Floater__MoveToSmoothSecondsTargetVel);
    NATIVE(Floater__MovingToPos);
    NATIVE(Floater__ClearMoveToPos);

    NATIVE(Floater__SetPath);
    NATIVE(Floater__SetPathSetAtEndPoint);
    NATIVE(Floater__GetPathDistanceFromT);
    NATIVE(Floater__SetPathDistanceFromT);
    NATIVE(Floater__GetPathAndDistance);
    NATIVE(Floater__SetPathAndDistance);
    NATIVE(Floater__SetPathAndDistanceActor);
    NATIVE(Floater__GetPathCurrentSegment);
    NATIVE(Floater__GetPathCurrentSpeed);
    NATIVE(Floater__SetPathCurrentSpeed);
    NATIVE(Floater__SetPathCurrentSpeedActor);
    NATIVE(Floater__GetPathLength);
    NATIVE(Floater__GetPathNearestT);
    NATIVE(Floater__SetPathAccelerationMaximum);
    NATIVE(Floater__SetPathKeepOriginalOrient);
    NATIVE(Floater__SetPathKeepOriginalOrientActor);
    NATIVE(Floater__GetPathHeading);
    NATIVE(Floater__GetPathPointFromT);
    NATIVE(Floater__GetPathPointFromDistance);
    NATIVE(Floater__GetPathHeadingOrPitchFromDistance);
    NATIVE(Floater__IsPathComplete);
    NATIVE(Floater__HasPath);
    NATIVE(Floater__SetFollowingPath);
    NATIVE(Floater__GetFollowingPath);
    NATIVE(Floater__SetStationary);
    NATIVE(Floater__SetAngularVelocity);
    NATIVE(Floater__PathReverse);
    NATIVE(Floater__PathReverseAtEnd);
    NATIVE(Floater__GetNearestPathDistance);

    NATIVE(Floater__RequestXVelocity);
    NATIVE(Floater__RequestYVelocity);
    NATIVE(Floater__RequestZVelocity);
    NATIVE(Floater__InitPathInfo);
    NATIVE(Floater__PtrIsPathComplete);
    NATIVE(Floater__SetFaceMovementDirection);
    NATIVE(Floater__SetFaceDirectionForward);

    NATIVE(Mover__FleeActor_InsidePaths);
    NATIVE(Mover__ReturnToPath);
    NATIVE(Mover__MoveForward);
    NATIVE(Mover__MoveBackward);
    NATIVE(Mover__AvoidPit);
    NATIVE(Mover__AvoidObstacle);
    NATIVE(Mover__CheckObstacleVector);
    NATIVE(Mover__CheckPitVector);
    NATIVE(Mover__GetJoystickWorldDir);
    NATIVE(Mover__GetJoystickYDir);

    NATIVE(Mover__GetPercentSubmerged);
    NATIVE(Mover__SetGravity);
    NATIVE(Mover__SetGravityToMover);
    NATIVE(Mover__GetGravity);
    NATIVE(Mover__SetDensity);
    NATIVE(Mover__GetDensity);
    NATIVE(Mover__CheckOnGround);
    NATIVE(Mover__SetGravity);
    NATIVE(Mover__EnableFriction);

    NATIVE(Mover__InitNavigate);
    NATIVE(Mover__SetNavigateAuxIgnore);
    NATIVE(Mover__SetNavigateCliffCheck);
    NATIVE(Mover__SetNavigateTargetAdjust);
    NATIVE(Mover__Navigate);
    NATIVE(Mover__IsPathClear);
    NATIVE(Mover__CheckForCliff);
    NATIVE(Mover__BallisticToTarget);
    NATIVE(Mover__BallisticYVelocityToReachHeight);
    NATIVE(Mover__IsBallisticOn);
    NATIVE(Mover__SetStepupHeight);
    NATIVE(Mover__MoverSetStepupHeight);
    NATIVE(Mover__PlaceOnGround);
    NATIVE(Mover__AlignWithGround);
    NATIVE(Mover__FindBestEscapeAngle);

    NATIVE(Mover__SetKeepAwayFromWall);
    NATIVE(Mover__SetAllowDisplace);
    NATIVE(Mover__Mount);
    NATIVE(Mover__Dismount);
    NATIVE(Mover__GetMount);
    NATIVE(Mover__SetSeatOffset);
    NATIVE(Mover__SetIgnoreGroundCol);
    NATIVE(Mover__GetRider);
    NATIVE(Mover__AdjustHeadingToAvoidObstacles);
    NATIVE(Mover__NoCliffFalls);
    NATIVE(Mover__SetIgnoreSupport);
    NATIVE(Mover__PlaneFitAlwaysVertical);
    NATIVE(Mover__SetPositionLocked);
    NATIVE(Mover__SetPlayerDisplace);

    // Collision boxes and attachers
    NATIVE(Protagonist__StartOBBChildList);
    NATIVE(Protagonist__AddChildOBB);
    NATIVE(Protagonist__FinishOBBChildList);
    NATIVE(Protagonist__EnableOBBChildList);
    NATIVE(Protagonist__ScaleChildOBB);
    NATIVE(Protagonist__MoveChildOBB);
    NATIVE(Protagonist__CreateAttacher);
    NATIVE(Protagonist__CreateModelAttacher);
    NATIVE(Protagonist__DestroyAttacher);
    NATIVE(Protagonist__EnableAttachers);
    NATIVE(Protagonist__SetInteractionHintImpotent);
    NATIVE(Protagonist__SetInteractionHintJuggernaut);
    NATIVE(Protagonist__SetInteractionHintNormal);
    NATIVE(Protagonist__GetOBBCenterXYZ);

    // Events, instances of the level, ropes
    NATIVE(Event__ResolveName);
    NATIVE(Instance__Show);
    NATIVE(Instance__Hide);
    NATIVE(Instance__ShowByName);
    NATIVE(Instance__HideByName);
    NATIVE(Instance__SetAlphaOther);
    NATIVE(Instance__ExistsByName);
    NATIVE(Instance__GetCenter);
    NATIVE(Instance__UVTextureScroll);
    NATIVE(Rope__SetFixedAttach);
    NATIVE(Rope__SetMovingAttach);
    NATIVE(Rope__ReleaseAttach);
    NATIVE(Rope__SetGrabable);

    // Debug output
    NATIVE(ScriptPrint);
    NATIVE(ScriptPrintInt);
    NATIVE(ScriptPrintFloat);
    NATIVE(ScriptPrintString);
    NATIVE(ScriptPrintConsole);
    NATIVE(ScriptPrintIntConsole);
    NATIVE(ScriptPrintFloatConsole);
    NATIVE(ScriptPrintStringConsole);
    NATIVE(ScriptAssertFalse);

    // State of the actor that runs the script
    NATIVE(GetPosition);
    NATIVE(GetPositionPointer);
    NATIVE(GetYRotation);
    NATIVE(GetYRotationActor);
    NATIVE(GetVelocity);
    NATIVE(GetVelocityPointer);
    NATIVE(GetAction);
    NATIVE(GetSecondaryAction);
    NATIVE(GetSubAction);
    NATIVE(GetActionNoSubAction);
    NATIVE(DeRefString);
    NATIVE(StoreIntPointer);
    NATIVE(StoreFloatPointer);
    NATIVE(GetGameSeconds);

    // Other actors
    NATIVE(GetOtherActorAction);
    NATIVE(GetOtherActorActionNoSubAction);
    NATIVE(GetOtherActorSubAction);
    NATIVE(GetOtherActorActionFlags);
    NATIVE(GetOtherActorFrame);
    NATIVE(GetOtherActorDistanceSquared);
    NATIVE(GetOtherActorXZDistanceSquared);
    NATIVE(GetOtherActorForwardVector);
    NATIVE(GetOtherActorVelocity);
    NATIVE(GetOtherActorBone);
    NATIVE(OtherActorCreateAttacher);
    NATIVE(CheckActorValid);
    NATIVE(GetEnvActorFromInstance);
    NATIVE(GetEnvActorFromInstanceIfExists);
    NATIVE(GetEnvActorFromInstanceName);
    NATIVE(IsEnvActorFromInstanceNameAvailable);
    NATIVE(GetInstanceFromName);

    // Entry points
    NATIVE(RegisterEventEntryPoint);
    NATIVE(RegisterPreScriptRestoreEntryPoint);
    NATIVE(RegisterPostScriptRestoreEntryPoint);
    NATIVE(StartEnvActorAnimation);
    NATIVE(JumpToEntryPoint);

    // Positions, angles and maths
    NATIVE(GetEnvActorPosition);
    NATIVE(GetYAngleToTarget);
    NATIVE(GetDeltaYAngleToTarget);
    NATIVE(GetYAngle);
    NATIVE(GetIntermediatePoint);
    NATIVE(GetRandomNum);
    NATIVE(GetRandomInt);
    NATIVE(GetLength);
    NATIVE(GetSqrt);
    NATIVE(GetPow);
    NATIVE(GetCos);
    NATIVE(GetSin);

    NATIVE(Device__GetID);

    // Sound
    NATIVE(Sound__Play3DSfx);
    NATIVE(Sound__Play2DSfx);
    NATIVE(Sound__Play2DSfxLoop);
    NATIVE(Sound__Play3DSfxExclusive);
    NATIVE(Sound__PlayVoiceOver);
    NATIVE(Sound__PlayVoiceOverFlags);
    NATIVE(Sound__KillVoiceOver);
    NATIVE(Sound__Play3DSfxLoop);
    NATIVE(Sound__IsVoiceOverPlaying);
    NATIVE(Sound__Kill2DSfxLoop);
    NATIVE(Sound__Kill3DSfxLoop);
    NATIVE(Sound__ChangePitch);
    NATIVE(Sound__ChangeVolume);

    NATIVE(Sfx__Init);
    NATIVE(Sfx__Play);
    NATIVE(Sfx__PlayAtPos);
    NATIVE(Sfx__PlayAtBone);
    NATIVE(Sfx__Stop);
    NATIVE(Sfx__IsPlaying);
    NATIVE(Sfx__ChangeVolume);
    NATIVE(Sfx__ChangePitch);
    NATIVE(Voice__Play);
    NATIVE(Voice__Stop);
    NATIVE(Voice__IsPlaying);

    // Named points, pointers, debug shapes
    NATIVE(GetNamedPoint);
    NATIVE(GetNamedAndNumberedPoint);
    NATIVE(GetNamedPointValues);
    NATIVE(GetNamedPointFromName);
    NATIVE(IncDataPtr);
    NATIVE(DeRefVect3P);
    NATIVE(DeRefVect3PP);
    NATIVE(Launch__AvatarTarget);
    NATIVE(PreloadFile);
    NATIVE(GetDistanceSquared);
    NATIVE(ScriptDrawSphere);
    NATIVE(ScriptDrawHeading);

    // Lights
    NATIVE(Light__SetPointLightPos);
    NATIVE(Light__CreatePointLight);
    NATIVE(Light__DestroyPointLight);
    NATIVE(Light__SetPointLightColor);
    NATIVE(Light__SetPointLightAttenuation);
    NATIVE(Light__Enable);
    NATIVE(Light__EnableByName);
    NATIVE(Light__GetPointLightAttenuation);
    NATIVE(Light__GetPointLightColorRGBA);
    NATIVE(Light__SetIntensity);
    NATIVE(Light__SetIntensityNoise);
    NATIVE(Light__SetQuadraticAttenuation);
    NATIVE(Light__AttachToActor);

    // Music, values and timers
    NATIVE(PauseMusic);
    NATIVE(StopMusic);
    NATIVE(QueueMusic);
    NATIVE(MoveToValue);
    NATIVE(MoveToZero);
    NATIVE(Timer__Create);
    NATIVE(Timer__Set);
    NATIVE(Timer__Destroy);

    // Actors given as an argument
    NATIVE(CActor__SetVelocity);
    NATIVE(CActor__GetVelocity);
    NATIVE(CActor__ChainsActive);

    // Lists
    NATIVE(List__New);
    NATIVE(List__Add);
    NATIVE(List__PrintConsole);
    NATIVE(List__Count);
    NATIVE(List__Contains);
    NATIVE(List__Delete);
    NATIVE(List__DeleteItemNumber);
    NATIVE(List__Destroy);
    NATIVE(List__Get);
    NATIVE(List__Set);
    NATIVE(List__Clear);
    NATIVE(List__FillWithIntancesFromBaseName);
    NATIVE(List__FillWithEnvActorsFromBaseName);
    NATIVE(List__FillWithNamedPointsFromBaseName);
    NATIVE(NamedPoint__Resolve);

    // Collision layers and maths
    NATIVE(Collision__EnableLayer);
    NATIVE(Collision__DisableLayer);
    NATIVE(Math__NormalAngle);
    NATIVE(Math__AngleDelta);
    NATIVE(Math__Sqrt);
    NATIVE(Math__Pow);
    NATIVE(Math__Sin);
    NATIVE(Math__Cos);
    NATIVE(Math__Vector3Length);
    NATIVE(Math__Vector3LengthSquared);
    NATIVE(Math__Vector2Length);
    NATIVE(Math__Vector2LengthSquared);
    NATIVE(Math__Vector3SafeNormalize);
    NATIVE(MathUtil__SetPointPosXZ);
    NATIVE(RotateVector);

    // Persistent data
    NATIVE(PersistentData__Set);
    NATIVE(PersistentData__Get);
    NATIVE(PersistentData__Add);
    NATIVE(PersistentData__SetLevel);
    NATIVE(PersistentData__GetLevel);
    NATIVE(PersistentData__SetGlobal);
    NATIVE(PersistentData__GetGlobal);
    NATIVE(PersistentData__AddGlobal);
    NATIVE(PersistentData__TallyDataByName);

    // Names and flags
    NATIVE(IsOtherActorThisInstanceName);
    NATIVE(String__IsEmpty);
    NATIVE(String__CompareNoCase);
    NATIVE(CheckFlag);
    NATIVE(CheckFlagAny);

    NATIVE(Simple__Create);
}
