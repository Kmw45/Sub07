// Fill out your copyright notice in the Description page of Project Settings.


#include "MGameMode.h"

#include "MPawn.h"

AMGameMode::AMGameMode()
{
	DefaultPawnClass = AMPawn::StaticClass();
}

