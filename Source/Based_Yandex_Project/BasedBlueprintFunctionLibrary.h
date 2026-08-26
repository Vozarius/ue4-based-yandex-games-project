// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BasedBlueprintFunctionLibrary.generated.h"
#if PLATFORM_HTML5
#include <emscripten/emscripten.h>
#endif
/**
 *
 */

UCLASS()
class BASED_YANDEX_PROJECT_API UBasedBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "BasedLibrary", meta = (DisplayName = "Show Default Ad"))
        static void ShowAd1(int32 LaunchCode);
    UFUNCTION(BlueprintCallable, Category = "BasedLibrary", meta = (DisplayName = "Show Video Ad"))
        static void ShowAd2(int32 LaunchCode);
    UFUNCTION(BlueprintCallable, Category = "BasedLibrary", meta = (DisplayName = "Check Yandex Language"))
        static void CallCheckLanguage();
    UFUNCTION(BlueprintCallable, Category = "BasedLibrary", meta = (DisplayName = "Send Ready Message"))
        static void CallLoadMessage();
    UFUNCTION(BlueprintCallable, Category = "BasedLibrary", meta = (DisplayName = "Convert Time To Text"))
        static void ConvertTimeToText(float Time, FString& OutMinutes, FString& OutSeconds, FString& OutMilliseconds);
    UFUNCTION(BlueprintCallable, Category = "BasedLibrary", meta = (DisplayName = "Focus On HTML5 Screen"))
        static void FocusHTML();
};
