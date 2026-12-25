// Registers the native functions that the game's scripts call, each under its name.
#define OWNS_8002F9E4
#include "game/functions.h"

// The scripts know a function by the name it has here. The last argument, passed on to the function, is always 0.
#define NATIVE(function) ts_RegisterNative((void*)function, #function, 0)

// Called once at startup, after the general script functions (Script__RegisterCommonNatives).
extern "C" void Script__RegisterGameNatives() {
    // Events and time
    NATIVE(TriggerEvent);
    NATIVE(TriggerEventData);
    NATIVE(TriggerEventDataToActor);
    NATIVE(TriggerEventToAll);
    NATIVE(ListenForEvents);
    NATIVE(GetFrameSec);
    NATIVE(SetGameTimerSpeed);

    // Searches
    NATIVE(GetNearestAvatar);
    NATIVE(GetNearestAvatarAction);
    NATIVE(GetNearestAvatarActionNoSubAction);
    NATIVE(GetNearestAvatarAngleToPos);
    NATIVE(GetNearestAvatarSubAction);
    NATIVE(GetNearestEnvActorByName);
    NATIVE(GetNearestEnvActorByNameNoConditions);

    // Paths
    NATIVE(GetSplinePath);
    NATIVE(DisableSplinePath);
    NATIVE(GetNearestPath);
    NATIVE(GetPathTNearestPoint);
    NATIVE(GetPathDistanceFromT);
    NATIVE(GetPathPointFromDistance);
    NATIVE(GetBPathForAPath);

    // Actors
    NATIVE(Actor__GetInstance);
    NATIVE(Actor__WeaponHitType);
    NATIVE(Actor__QueryFlowVector);
    NATIVE(Actor__SetInstanceName);
    NATIVE(Actor__GetColSpherePos);
    NATIVE(Actor__VectorAtBodyToWorld);
    NATIVE(Actor__HideBone);
    NATIVE(Instance__SetClockwiseVertices);

    NATIVE(Simple__GetAlpha);
    NATIVE(Simple__GetHiddenFromActor);
    NATIVE(Simple__ConfirmCategoryNoSupport);
    NATIVE(Simple__ConfirmCategoryRhinoTarget);
    NATIVE(Simple__ConfirmCategoryCanGrabPickup);
    NATIVE(Simple__GetWeaponHitMessageInfo);
    NATIVE(Simple__SetWeaponHitResponse);
    NATIVE(Simple__GetWeaponHitID);
    NATIVE(Simple__GetWeaponDamage);
    NATIVE(Simple__GetPickupHitMessageInfo);
    NATIVE(Simple__GetPickupHitType);
    NATIVE(Simple__SetPickupHitResponse);
    NATIVE(Simple__GetComboBoxSelection);
    NATIVE(Simple__GetCheckBoxSelection);
    NATIVE(Simple__GetFloatSelection);
    NATIVE(Simple__GetIntSelection);
    NATIVE(Simple__GetStringAttribute);
    NATIVE(Simple__GetRadioSelection);
    NATIVE(Simple__GetBonePosition);
    NATIVE(Simple__SetPosition);
    NATIVE(Simple__GetPosition);
    NATIVE(Simple__HidePtr);
    NATIVE(Simple__CreateSplash);
    NATIVE(Simple__SetBoundingSphereRadius);

    // Weapons
    NATIVE(Catapult__Create);
    NATIVE(Catapult__ShowWeapon);
    NATIVE(Catapult__LaunchWeapon);

    NATIVE(Fighter__AddWeapon);
    NATIVE(Fighter__SelectWeapon);
    NATIVE(Fighter__EnableWeapon);
    NATIVE(Fighter__FireWeapon);
    NATIVE(Fighter__FireWeaponAtTarget);
    NATIVE(Fighter__FireWeaponInAccurately);
    NATIVE(Fighter__LobWeapon);
    NATIVE(Fighter__LobWeaponAtTarget);
    NATIVE(Fighter__LobWeaponInAccurately);
    NATIVE(Fighter__FireWeaponSpread);
    NATIVE(Fighter__FireWeaponRandomCube);
    NATIVE(Fighter__WeaponSelected);
    NATIVE(Fighter__SetWeaponHand);
    NATIVE(Fighter__SetWeaponMouth);
    NATIVE(Fighter__SetWeaponHead);
    NATIVE(Fighter__SetWeaponJaw);
    NATIVE(Fighter__SetWeaponSrlacTenticle);
    NATIVE(Fighter__LobWeaponSpreadAtTarget);
    NATIVE(Fighter__FireWeaponSpreadArc);
    NATIVE(Fighter__PiranhaSearchForPrey);
    NATIVE(Fighter__DragonBreathHit);

    // Pickups and missiles
    NATIVE(Pickup__Create);
    NATIVE(Pickup__SetMagnetDelay);
    NATIVE(Pickup__Destroy);
    NATIVE(Pickup__DisableBlowUp);
    NATIVE(Pickup__SpawnedByJar);
    NATIVE(Pickup__Disable);
    NATIVE(Pickup__Enable);
    NATIVE(Pickup__SpawnFeatherFromWeaponHit);
    NATIVE(Pickup__OverrideEmitter);
    NATIVE(Pickup__SetStationary);
    NATIVE(Pickup__SetDeathTimer);
    NATIVE(Pickup__ForceRespawnNextFrame);

    NATIVE(Missile__GetWeaponID);
    NATIVE(Missile__OverrideNextIgnoreActor);

    // Emitters, plant men and control surfaces
    NATIVE(Attacher__EmitterUpdateDelay);
    NATIVE(HomePlantmanInOnAvatar);
    NATIVE(PlantminiGetHeading);
    NATIVE(GetControlSurface);
    NATIVE(DeleteControlSurface);

    // Attacks
    NATIVE(TriggerGrenadeBlast);
    NATIVE(GetGrenadeInRange);
    NATIVE(GetGrenadeDist);
    NATIVE(GetGrenadeYAngle);
    NATIVE(GetGrenadeBlastLaunchVector);
    NATIVE(AttackEnemyRadius);
    NATIVE(KungLaoEnemyTargetCheck);
    NATIVE(ThwarkThrowTargetCheck);
    NATIVE(LightningStrike);
    NATIVE(HitCheckAttackEnemyRadius);

    // Cutscenes
    NATIVE(Cutscene__Play);
    NATIVE(Cutscene__PlayParams);
    NATIVE(Cutscene__IsPlaying);
    NATIVE(Cutscene__Abort);
    NATIVE(Cutscene__AddBlackCinemaBars);
    NATIVE(Cutscene__RemoveBlackCinemaBars);
    NATIVE(Cutscene__SetLeaveCamera);
    NATIVE(Cutscene__SetDontSaveCamera);
    NATIVE(Cutscene__RestoreCamera);

    // Cameras
    NATIVE(Camera__EnableTransitions);
    NATIVE(Camera__Cut);
    NATIVE(Camera__CutTarget);
    NATIVE(Camera__PathCut);
    NATIVE(Camera__SetPathCamHeight);
    NATIVE(Camera__PathActive);
    NATIVE(Camera__Shake);
    ts_RegisterNative((void*)Camera__StartShake_800170AC, "Camera__StartShake", 0);
    NATIVE(Camera__StopShake);

    NATIVE(Camera__GetFollowCamDist);
    NATIVE(Camera__SetFollowCamDist);
    NATIVE(Camera__GetFollowCamHeight);
    NATIVE(Camera__SetFollowCamHeight);
    NATIVE(Camera__GetFollowCamFocusHeight);
    NATIVE(Camera__SetFollowCamFocusHeight);
    NATIVE(Camera__InFollowCamAttribVolume);
    NATIVE(Camera__SetTransitionTime);

    NATIVE(Camera__UserCamStart);
    NATIVE(Camera__UserCamEnd);
    NATIVE(Camera__UserCamStartPlayer);
    NATIVE(Camera__UserCamEndPlayer);
    NATIVE(Camera__UserCamSetTargetActor);
    NATIVE(Camera__UserCamFrontCamSetCActor);
    NATIVE(Camera__UserCamFrontCamSetAngleAndOffset);
    NATIVE(Camera__UserCamFrontChangeProperties);

    NATIVE(Camera__StickCamStart);
    NATIVE(Camera__StickCamEnd);
    NATIVE(Camera__StickCamSetCActorPlayer);
    NATIVE(Camera__StickCamSetAngleAndOffsetPlayer);
    NATIVE(Camera__StickCamSetXModelOffsetPlayer);
    NATIVE(Camera__StickChangePropertiesPlayer);
    NATIVE(Camera__StickCamSetFocusAboveActor);

    NATIVE(Camera__SmoothBegin);
    NATIVE(Camera__SmoothEnd);
    NATIVE(Camera__SmoothToPosition);
    NATIVE(Camera__SmoothToLook);
    NATIVE(Camera__SmoothTo);
    NATIVE(Camera__SmoothGetPosition);
    NATIVE(Camera__SmoothGetLook);

    NATIVE(Camera__DisableUserInput);
    NATIVE(Camera__EnableUserInput);
    NATIVE(Camera__DisableUserInputMaster);
    NATIVE(Camera__EnableUserInputMaster);
    NATIVE(Camera__AreControlsActive);
    NATIVE(Camera__EnableCamInput);

    NATIVE(Camera__SetFollowCamPos);
    NATIVE(Camera__GetFollowCamPos);
    NATIVE(Camera__GetFollowCamLook);
    NATIVE(Camera__FollowCamReset);
    NATIVE(Camera__IsFollowCam);
    NATIVE(Camera__GetFollowCamHeading);
    NATIVE(Camera__GetCurrentCamPos);
    NATIVE(Camera__GetCurrentCamLook);
    NATIVE(Camera__SetFOV);
    NATIVE(Camera__GetFOV);

    // The avatar
    NATIVE(Avatar__RequestStandardRoam);
    NATIVE(Avatar__SetHealth);
    NATIVE(Avatar__ReduceHealth);
    NATIVE(Avatar__GetHealth);
    NATIVE(Avatar__EnableControls);
    NATIVE(Avatar__Hide);
    NATIVE(Avatar__GetSelectedWeaponID);
    NATIVE(Avatar__AddItemToInventory);
    NATIVE(Avatar__RemoveItemFromInventory);
    NATIVE(Avatar__CheckForInventoryItem);
    NATIVE(Avatar__CheckForInventoryHandItem);
    NATIVE(Avatar__PlaceInWorld);
    NATIVE(Avatar__PlaceInWorldXYZ);
    NATIVE(Avatar__IsActorAvatar);
    NATIVE(Avatar__GetAvatarID);
    NATIVE(Avatar__GetProximityToPath);
    NATIVE(Avatar__IsRoamSheep);
    NATIVE(Avatar__IsRoamSheepMode);
    NATIVE(Avatar__IsSwimming);
    NATIVE(Avatar__RemoveHandItem);
    NATIVE(Avatar__GetInventoryItemCount);
    NATIVE(Avatar__GetHeading);
    NATIVE(Avatar__SetHeading);
    NATIVE(Avatar__AddWeapon);
    NATIVE(Avatar__SelectWeapon);
    NATIVE(Avatar__RemoveWeapon);
    NATIVE(Avatar__SetWeaponShotDirToBone);
    NATIVE(Avatar__LaunchWeapon);
    NATIVE(Avatar__LaunchWeaponSpecial);
    NATIVE(Avatar__LaunchWeaponNoShotDir);
    NATIVE(Avatar__LaunchWeaponAtTarget);
    NATIVE(Avatar__WeaponHand);
    NATIVE(Avatar__ShowWeapon);
    NATIVE(Avatar__HideWeapon);
    NATIVE(Avatar__GetAction);
    NATIVE(Avatar__GetSecondaryAction);
    NATIVE(Avatar__GetInventoryIdFromPickupName);
    NATIVE(Avatar__SetSpawnPoint);
    NATIVE(Avatar__SetSpawnPointPos);
    NATIVE(Avatar__Respawn);
    NATIVE(Avatar__Kill);
    NATIVE(Avatar__DeductJujuMana);
    NATIVE(Avatar__StartAnimation);
    NATIVE(Avatar__IsCarryingSheep);
    NATIVE(Avatar__HealingFeathers);
    NATIVE(Avatar__AnimateWeapon);
    NATIVE(Avatar__IsActorInLineOfSight);
    NATIVE(Avatar__BodyFall);
    NATIVE(Avatar__Dying);
    NATIVE(Avatar__IsOnGround);
    NATIVE(Avatar__TurnTowardCamera);
    NATIVE(Avatar__SetAnimScriptVarInt);
    NATIVE(Avatar__StartDoorTimer);
    NATIVE(Avatar__ResetDoorTimer);
    NATIVE(Avatar__MountRide);
    NATIVE(Avatar__IsCurrentGuise);
    NATIVE(Avatar__SetHitFlags);
    NATIVE(Avatar__GetHitFlags);
    NATIVE(Avatar__YVelocityToReachHeight);
    NATIVE(Avatar__SetGlideCameraParms);
    NATIVE(Avatar__SetNoLedgeHang);
    NATIVE(Avatar__SetAnim2ThwarkState);
    NATIVE(Avatar__IsDreamShaker);
    NATIVE(Avatar__SetAnim2Action2);
    NATIVE(Avatar__ExitProne);

    // Trigger boxes
    NATIVE(TriggerBox__Reset);
    NATIVE(TriggerBox__Reset2);
    NATIVE(TriggerBox__CacheInstances);
    NATIVE(TriggerBox__DestroyInstances);
    NATIVE(TriggerBox__TriggerInstances);
    NATIVE(TriggerBox__PurgeInstances);
    NATIVE(TriggerBox__SetEnabled);
    NATIVE(TriggerBox__FallDie__Triggered);
    NATIVE(TriggerBox__WaterDeath__Triggered);

    // Game state
    NATIVE(Game__IsCurrentLevel);
    NATIVE(Game__GetAvatar);
    NATIVE(Game__GetThisAvatar);
    NATIVE(Game__GetAvatarFromPlayerNum);
    NATIVE(Game__SwitchToLevel);
    NATIVE(Game__WarpToShrine);
    NATIVE(Game__WarpToEntryPoint);
    NATIVE(Game__QuitGame);
    NATIVE(Game__EndDemo);
    NATIVE(Game__CheckLevelAllowed);
    NATIVE(Game__AnyButtonPressed);
    NATIVE(Game__ActionButtonPressed);
    NATIVE(Game__ActionButtonDown);
    NATIVE(Game__RestoreForReset);
    NATIVE(Game__RestoreOnTaksDeath);
    NATIVE(Game__FadeOutLikeThis);
    NATIVE(Game__FadeInLikeThis);
    NATIVE(Game__FadeOut);
    NATIVE(Game__FadeIn);
    NATIVE(Game__IsFading);
    NATIVE(Game__FadeAudioOut);
    NATIVE(Game__FadeAudioIn);
    NATIVE(Game__SetMusicVolume);
    NATIVE(Game__GetMusicVolume);
    NATIVE(Game__ChangeMusic);
    NATIVE(Game__ShowCustomHint);
    NATIVE(Game__GetNewRandomInt);
    NATIVE(Game__GetNewRandomIntList);

    NATIVE(SaveGame__BookmarkLevel);
    NATIVE(SaveGame__UseBookmarkForSaves);
    NATIVE(SaveGame__DisableSaveGame);

    // Animals
    NATIVE(Sheep__IsActorSheep);
    NATIVE(Sheep__MovingForward);

    NATIVE(Animal__CheckForActor);
    NATIVE(Animal__CheckCollision);
    NATIVE(Animal__InitHeadControl);
    NATIVE(Animal__EnableHeadControl);
    NATIVE(Animal__StartRunFromScaryActor);
    NATIVE(Animal__GetEnemyGroupCount);
    NATIVE(Animal__IsActorExplodingBarrel);
    NATIVE(Animal__Debug);

    NATIVE(Bear__HasCatapultTarget);
    NATIVE(Bear__RammedAvatar);
    NATIVE(Bear__GetBeehiveTarget);
    NATIVE(Bear__GrabTak);
    NATIVE(Bear__SwingBeehive);
    NATIVE(Bear__SetTrampolineDelayTimes);

    NATIVE(Boar__RammedActor);
    NATIVE(Boar__CheckFollowStink);
    NATIVE(Boar__GetHitMoveToPos);
    NATIVE(Boar__IgnoreCarriedSheep);

    NATIVE(Gator__GetLeaperGuard2Position);
    NATIVE(Gator__Leap);
    NATIVE(Gator__CheckLeap);
    NATIVE(DeathGator__IsWaterValid);

    NATIVE(Flea__Collided);
    NATIVE(Flea__GetCollisionPickupType);

    NATIVE(Frog__WatchFlea);
    NATIVE(Frog__Grindline);
    NATIVE(Frog__ReactToHit);
    NATIVE(Frog__RunAlongCircle);

    NATIVE(Squirrel__CalculateTarget);
    NATIVE(VineAttach__CheckForAttachedRope);
    NATIVE(Squirrel__SpecialAcornSprayTarget);

    // Bridges, stink flies and the alchemy cage
    NATIVE(WoodyBridge__AdjustRopes);
    NATIVE(WoodyBridge__SetRopes);
    NATIVE(HangingBridge__Advance);
    NATIVE(Stink__InitializeFly);
    NATIVE(Stink__UpdateFly);
    NATIVE(Cage__AdvanceMagicEmitter);

    NATIVE(AlchemyAnimal_IsThisMyModelName);
    NATIVE(AlchemyAnimal__GiveAlchemyAmount);

    // Enemies
    NATIVE(Enemy__SetState);
    NATIVE(Enemy__AddToGroup);
    NATIVE(Enemy__IsActorEnemy);
    NATIVE(Enemy__GetHealth);
    NATIVE(Enemy__SetSpawnedHeadingAndVelocity);
    NATIVE(Enemy__KillAllSpawned);

    NATIVE(EnemyGroup__Activate);
    NATIVE(EnemyGroup__RequestDeathEvent);
    NATIVE(EnemyGroup__SurroundTak);
    NATIVE(EnemyGroup__GetCount);
    NATIVE(EnemyGroup__GetNumShaman);
    NATIVE(EnemyGroup__IsAllDead);
    NATIVE(EnemyGroup__IsAllShamanDead);
    NATIVE(EnemyGroup__TeleportOffset);

    // Level objects, paths and spawn points
    NATIVE(Exploder__SetActorSpawnedFromScript);
    NATIVE(Env__IsThisMyName);
    NATIVE(Tippy__CalcTiltAngle);
    NATIVE(Path__TFromPoint);
    NATIVE(PathORB__SetSpeed);
    NATIVE(Get_LevelScriptValue);
    NATIVE(Explode);
    NATIVE(ClearAttackButtonComboArray);

    NATIVE(SpawnGenerator__GetSpawnPoint);
    NATIVE(SpawnGenerator__GetRandomVelocity);
    NATIVE(CheckPoint__SetDestination);
    NATIVE(SandSnow__IsLevelSandOrSnow);

    // Dinky games
    NATIVE(DinkMeters__FightStart);
    NATIVE(DinkMeters__FightEnd);
    NATIVE(DinkMeters__FightUpdate);
    NATIVE(DinkMeters__ArenaStart);
    NATIVE(DinkMeters__ArenaEnd);
    NATIVE(DinkMeters__ArenaUpdate);
    NATIVE(DinkMeters__FightSetToZero);
    NATIVE(DinkMeters__UpdateMeters);
    NATIVE(DinkMeters__ShowWhoWon);
    NATIVE(DinkMeters__CreateWhoWon);

    NATIVE(DinkPhoenix__IsPhoenixOnFire);
    NATIVE(DinkPhoenix__IsActorSunSprite);
    NATIVE(DinkPhoenix__FindRandomNamedPoint);
    NATIVE(DinkPhoenix__FindSunspriteTarget);
    NATIVE(DinkPhoenix__KillMissiles);

    NATIVE(DinkyGames__ShowProgressMeters);
    NATIVE(DinkyGames__DestroyProgressMeters);
    NATIVE(DinkyGames__ShowSplitScreenBorder);
    NATIVE(DinkyGames__HideSplitScreenBorder);
    NATIVE(DinkyGames__DestroySplitScreenBorder);
    NATIVE(DinkyGames__UpdateSplitScreenBorder);
    NATIVE(DinkyGames__UpdateProgressMeters);
    NATIVE(DinkyGames__UpdateProgressMetersWithLaps);
    NATIVE(DinkyGames__UpdateGoingWrongWay);
    NATIVE(DinkyGames__IsGameOnePlayer);
    NATIVE(DinkyGames__ShowCountDownNumberPaused);
    NATIVE(DinkyGames__ShowCountDownNumber);
    NATIVE(DinkyGames__ShowStartUpMenu);
    NATIVE(DinkyGames__ShowTimeLimit);
    NATIVE(DinkyGames__ShowTime);
    NATIVE(DinkyGames__StopTimer);
    NATIVE(DinkyGames__GetTime);
    NATIVE(DinkyGames__GetScore);
    NATIVE(DinkyGames__SetScore);
    NATIVE(DinkyGames__ShowScore);
    NATIVE(DinkyGames__ShowScoreWithIcon);
    NATIVE(DinkyGames__SetLap);
    NATIVE(DinkyGames__ShowLap);
    NATIVE(DinkyGames__ShowGoingWrongWay);
    NATIVE(DinkyGames__ShowWinLossMessage);
    NATIVE(DinkyGames__CleanMenus);
    NATIVE(DinkyGames__IsTriggerBoxName);
    NATIVE(DinkyGames__ArenaShowRound);
    NATIVE(DinkyGames__SplitScreen);
    NATIVE(DinkyGames__GetEnemyCount);

    NATIVE(Camera__SetSpectatorMode);
    NATIVE(DinkySnow__GetGameMode);
    NATIVE(DinkyPhoenix__CheckAvatarForScaling);

    NATIVE(DinkyTemple__GetGameTextureName);
    NATIVE(DinkyTemple__GetFreePlay);
    NATIVE(DinkyTemple__SetRoundPlay);
    NATIVE(DinkyTemple__GetNumberOfRounds);
    NATIVE(DinkyTemple__SetNumberOfRounds);
    NATIVE(DinkyTemple__StartDinkyGame);
    NATIVE(DinkyTemple__InitializeMiniGame);
    NATIVE(DinkyTemple__LeaveDinkyTemple);
    NATIVE(DinkyTemple__PromptForReset);
    NATIVE(DinkyTemple__SetDefaultPlayer);
    NATIVE(DinkyTemple__SelectNextCharacter);
    NATIVE(DinkyTemple__SelectNextWorld);
    NATIVE(DinkyTemple__SetNumberOfPlayers);
    NATIVE(DinkyTemple__GetNumberOfPlayers);
    NATIVE(DinkyTemple__LockControls);
    NATIVE(DinkyTemple__ShowSelectionDescription);
    NATIVE(DinkyTemple__HideSelectionDescription);
    NATIVE(DinkyTemple__ShowSelectedMiniGameName);
    NATIVE(DinkyTemple__HideSelectedMiniGameName);
    NATIVE(DinkyTemple__IncrementNumberofWins);
    NATIVE(DinkyTemple__RandomizeDinkyGame);
    NATIVE(DinkyTemple__GetNumberOfWins);
    NATIVE(DinkyTemple__GetRoundsTarget);
    NATIVE(DinkyTemple__SetLastPlayerToWin);
    NATIVE(DinkyTemple__GetLastPlayerToWin);
    NATIVE(DinkyTemple__GetTempleEnterWay);
    NATIVE(DinkyTemple__SetTempleEnterWay);
    NATIVE(DinkyTemple__GetCurrentRound);
    NATIVE(DinkyTemple__SetCurrentRound);
    NATIVE(DinkyTemple__CheckForUnlockedGamesandCharacters);
    NATIVE(DinkyTemple__ChracterUnlocked);
    NATIVE(DinkyTemple__GetCharacterNumber);
    NATIVE(DinkyTemple__ResetNumberOfWins);
    NATIVE(DinkyTemple__ShowPlayerLockedText);
    NATIVE(DinkyTemple__HidePlayerLockedText);
    NATIVE(DinkyTemple__ShowFreeAndRoundText);
    NATIVE(DinkyTemple__HideFreeAndRoundText);
    NATIVE(DinkyTemple__ShowBackAndAdvance);
    NATIVE(DinkyTemple__ShowHelp);
    NATIVE(DinkyTemple__HideHelp);
    NATIVE(DinkyTemple__Play2DSound);
    NATIVE(DinkyTemple__Play3DSound);
    NATIVE(DinkyTemple__InitializeText);
    NATIVE(DinkyTemple__DestroyText);
    NATIVE(DinkyTemple__CheckForTwoControllers);

    NATIVE(DinkyDart__DisablePlate);
    NATIVE(DinkyDart__EnablePlate);
    NATIVE(DinkyDart__GetGroupFromName);
    NATIVE(DinkyDart__SetupGroup);
    NATIVE(DinkyHead__ResetAvatarHeadSize);
    NATIVE(DinkyBoardingGames__ResetBoard);

    // Health bars
    NATIVE(Hud__ForceShowHealth);
    NATIVE(Hud__InitializeEnemyHealthBar);
    NATIVE(Hud__DeleteEnemyHealthBar);
    NATIVE(Hud__UpdateEnemyHealthBar);

    // Bees
    NATIVE(Beehive__GetBonePos);
    NATIVE(Beeswarm__UpdateOrbit);
    NATIVE(Bees__AdjustNavigateTarget);

    // Rifts
    NATIVE(Rift__SpawnEffect);
    NATIVE(Rift__OpenCloseEffect);
    NATIVE(DreamCollapse__Create);
    NATIVE(DreamCollapse__Move);
    NATIVE(RiftBreakEffect);

    // Mummies
    NATIVE(Mummy__HeadFallOff);
    NATIVE(Mummy__HeadReAttach);
    NATIVE(Mummy__ShouldFollowDave);
    NATIVE(Mummy__ShouldHeBeBonked);
    NATIVE(Mummy__AttachWeapon);

    // Village: the tuning of Needlz and Pinz
    NATIVE(TVillage__GetNeedlzParameters);
    NATIVE(TVillage__GetPinzParameters);
    NATIVE(TVillage__ThrowAvatar);

    // Bolas
    NATIVE(BolasCreateSwoosh);
    NATIVE(BolasDeleteSwoosh);
    NATIVE(BolasGrapnelPull);

    // Flexible camera
    NATIVE(FlexibleCamera__RemoveAllBehaviors);
    NATIVE(FlexibleCamera__AddBehavior);
    NATIVE(FlexibleCamera__CreateFCB_MassMovement);
    NATIVE(FlexibleCamera__CreateFCB_CollisionSphere);
    NATIVE(FlexibleCamera__CreateFCB_SplineBased);
    NATIVE(FlexibleCamera__CreateFCB_LineOfSite);
    NATIVE(FlexibleCamera__CreateFCB_DoubleCollisionSphere);

    // Planetarium
    NATIVE(Planetarium__SetCannonAngle);
    NATIVE(Planetarium__GetCannonAngle);
    NATIVE(Planetarium__IsRidingCannon);
    NATIVE(Planetarium__IsActorCharge);
    NATIVE(Planetarium__IsActorFlea);
    NATIVE(Planetarium__GetNtcrkrSpeed);
    NATIVE(Planetarium__GetNtcrkrDistFromT);
    NATIVE(Planetarium__SetCannonActive);
    NATIVE(Planetarium__SetAllowedRotationAngle);
    NATIVE(Planetarium__SetCannonType);
    NATIVE(Planetarium__GunkFuseRegisterHit);
    NATIVE(Planetarium__RotateBoneVelTower);
    NATIVE(Planetarium__TowerFindGunkBonePosHide);
    NATIVE(Planetarium__TowerFindGunkBonePosShow);
    NATIVE(Planetarium__TowerIsAllGunkClear);
    NATIVE(Planetarium__TowerHideAllGunk);
    NATIVE(Planetarium__AreMultSwitchesActive);
    NATIVE(Planetarium__MonitorLOD);

    // Collision filters
    NATIVE(Protagonist__SetPositiveExcludePlayer);
    NATIVE(Protagonist__SetPositiveExcludeTerrain);
    NATIVE(Protagonist__SetPositiveIncludeTerrain);
    NATIVE(Protagonist__SetPositiveExcludeRoamer);
    NATIVE(Protagonist__SetPositiveIncludeRoamer);
    NATIVE(Protagonist__SetPositiveExcludeRope);
    NATIVE(Protagonist__SetCategoryNoSupport);
    NATIVE(Protagonist__ClearCategoryNoSupport);
    NATIVE(Protagonist__SetPositiveExcludeRiftKill);
    NATIVE(Protagonist__SetPositiveExcludeCharge);

    // Rift world and floaters
    NATIVE(RiftWorld_LaunchTakIntoRift);
    NATIVE(RiftWorld__IsActorRiftKillFloater);
    NATIVE(RiftWorld__GetRiftKillCActor);
    NATIVE(IsActorFloater);
    NATIVE(SetFloaterParms);

    NATIVE(SwingingBlock__RammedActor);

    // Nightmare and Dream Tower
    NATIVE(Nightmare__IsActorSrLac);
    NATIVE(Nightmare__FillListWithNightmareObjects);
    NATIVE(Nightmare__FillSrLacList);
    NATIVE(Nightmare__IsActorCatapult);
    NATIVE(Nightmare__SrlacTenticleHitTak);
    NATIVE(Nightmare__SrlacTenticleGroundPound);
    NATIVE(Nightmare__SrlacHeadHitTak);
    NATIVE(Nightmare__SrlacGetAvatarTarget);
    NATIVE(Nightmare__IsBlobbieHit);
    NATIVE(Nightmare__SpawnMiniPickups);

    NATIVE(DreamTower__SetStageOneCamera);
    NATIVE(DreamTower__UpdateStageOneCamera);
    NATIVE(DreamTower__SetStageTwoCamera);
    NATIVE(DreamTower__MoveSplineToCamera);
    NATIVE(DreamTower__TurnOnFallingEffect);
    NATIVE(DreamTower__FireWeaponLead);
    NATIVE(DreamTower__BigDestruction);
    NATIVE(DreamTower__BallisticToTarget);

    NATIVE(Simple__AttachAIScript);
    NATIVE(Effect__SetFullScreenEffect);

    // River runs
    NATIVE(RR1LevelEndMenu);
    NATIVE(RR2_KillAllWoodies);
    NATIVE(RR2_MarkAllWoodiesAsWeak);
    NATIVE(RR2_GetWoodyCount);
    NATIVE(RRWoody__RespawnOnSpline);
    NATIVE(PathCamera__GetSpeed);
    NATIVE(PathCamera__SetSpeed);

    NATIVE(RR_TakAttak);
    NATIVE(IsTakInABarrel);
    NATIVE(IsTakInAKayak);
    NATIVE(CreateFloatingBarrelBits);

    // Level scripts
    NATIVE(Day2__Start);
    NATIVE(Day2__LowerBearPlatform);

    NATIVE(Level__EnvActorGoToSet);
    NATIVE(Level__IsSubStringInNamedPtName);
    NATIVE(Level__MoverMoveToPosSeconds);
    NATIVE(Level__MoverMovingToPos);
    NATIVE(Level__GetEnvActorByBaseNameAndID);
    NATIVE(AnmlTmpl__CreateCollLayerList);

    // Exploders
    NATIVE(Exploder__Explode);
    NATIVE(Exploder__SetupPieces);
    NATIVE(Exploder__SetupParticles);
    NATIVE(Exploder__SetupSound);
    NATIVE(Exploder__SetSpecialAttack);
    NATIVE(Exploder__SetMeleeBreaks);
    NATIVE(Exploder__SetProjectileBreaks);

    // Single features
    NATIVE(Dummy__ProcessIdleMovement);
    NATIVE(Dummy__ProcessSwoop);
    NATIVE(Dinky_ShouldRestartWhenOver);
    NATIVE(EnvActor__IsActorType);
    NATIVE(Avatar__SetUseEvent);
    NATIVE(MirrorImage__Update);
    NATIVE(Pressure__GetFloat);

    NATIVE(Final__TGAIListCreate);
    NATIVE(Final__TGAIListAdd);
    NATIVE(Final__TGAIListGet);
    NATIVE(Final__TGAIListDestroy);
    NATIVE(Final__AvatarGetHeldWeapon);
    NATIVE(Simple__GetModelName);
    NATIVE(Avatar__SetTrampBounceCamera);

    NATIVE(Eagle__AdjustPath);
    NATIVE(Eagle__DirectionalAttachActor);
    NATIVE(Eagle__Create);
    NATIVE(Eagle__RestoreSelfAndTarget);

    NATIVE(Avatar__StopSpiritAttack);
    NATIVE(Simple__OtherSimpleAlphaToTarget);
    NATIVE(FakeCredits__Roll);
    NATIVE(Night4__SpawnManaForSectionFromBasename);

    NATIVE(Tlaloc__FireGroundLightning);
    NATIVE(Tlaloc__GroundPound);
    NATIVE(Tlaloc__FinalFightParams);
    NATIVE(IsJujuAttackAvailable);
    NATIVE(Avatar__PlayVoiceOver);
}
