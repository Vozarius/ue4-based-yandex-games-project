// Fill out your copyright notice in the Description page of Project Settings.


#include "BasedBlueprintFunctionLibrary.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/UnrealType.h"
#include "Sound/SoundClass.h"
#include "Components/AudioComponent.h"
#include "EngineUtils.h"
#include "Engine/Level.h"
#include "Engine/GameInstance.h"


#if PLATFORM_HTML5
#include <emscripten/emscripten.h>
#endif

void UBasedBlueprintFunctionLibrary::ShowAd1(int32 LaunchCode)
{
    UE_LOG(LogTemp, Display, TEXT("Attempting to show ad with LaunchCode: %d"), LaunchCode);

#if PLATFORM_HTML5
    // Получаем текущий мир
    UWorld* World = GEngine ? GEngine->GetWorldContexts()[0].World() : nullptr;
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("World not found!"));
        return;
    }

    // Получаем GameInstance
    UGameInstance* GameInstance = World->GetGameInstance();
    if (!GameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance not found!"));
        return;
    }

    // Проверяем, что это Blueprint GameInstance
    if (GameInstance->GetClass()->GetName().Contains(TEXT("Based_Game_Instance_C")))
    {
        static FName AdTimerVarName("Ad_Timer");
        static FName PauseStateVarName("Pause_State");

        // Ищем переменные Ad_Timer и Pause_State
        UProperty* AdTimerProp = GameInstance->GetClass()->FindPropertyByName(AdTimerVarName);
        UProperty* PauseStateProp = GameInstance->GetClass()->FindPropertyByName(PauseStateVarName);

        if (AdTimerProp && AdTimerProp->IsA(UFloatProperty::StaticClass()) &&
            PauseStateProp && PauseStateProp->IsA(UBoolProperty::StaticClass()))
        {
            UFloatProperty* FloatProp = Cast<UFloatProperty>(AdTimerProp);
            UBoolProperty* BoolProp = Cast<UBoolProperty>(PauseStateProp);

            if (FloatProp && BoolProp)
            {
                float AdTimerValue = FloatProp->GetPropertyValue_InContainer(GameInstance);
                if (AdTimerValue <= 0.1f)
                {
                    // Устанавливаем Ad_Timer = 60 и Pause_State = true
                    FloatProp->SetPropertyValue_InContainer(GameInstance, 30.0f);
                    BoolProp->SetPropertyValue_InContainer(GameInstance, true);
                    UE_LOG(LogTemp, Display, TEXT("Ad_Timer set to 60 and Pause_State set to true"));

                    // Показываем рекламу через JS
                    EM_ASM_({
                        console.log('ShowAd1 called from C++ with launchCode: ' + $0);
                        ShowAdv1($0);
                        }, LaunchCode);
                }
                else
                {
                    UE_LOG(LogTemp, Warning, TEXT("Ad not shown. Ad_Timer is still active: %f"), AdTimerValue);
                }
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Ad_Timer or Pause_State properties not found or invalid types"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance is not Based_Game_Instance"));
    }

#else
    UE_LOG(LogTemp, Warning, TEXT("ShowAd works only on HTML5 platform"));
#endif
}

void UBasedBlueprintFunctionLibrary::ShowAd2(int32 LaunchCode)
{
    UE_LOG(LogTemp, Display, TEXT("Showing Video Ad with LaunchCode: %d"), LaunchCode);

#if PLATFORM_HTML5
    EM_ASM_({
        console.log('ShowAd2 called from c++ with launchCode: ' + $0);
        ShowAdv2($0); // ? передаём LaunchCode в JS
        }, LaunchCode);
#else
    UE_LOG(LogTemp, Warning, TEXT("ShowAd works only on HTML5 platform"));
#endif
}

void UBasedBlueprintFunctionLibrary::CallCheckLanguage()
{
#if PLATFORM_HTML5
    EM_ASM(
        {
            console.log('Calling JS function checkLanguage from C++');
            checkLanguage();
        }
    );
#else
    UE_LOG(LogTemp, Warning, TEXT("CheckLanguage works only on HTML5 platform"));
#endif
}

void UBasedBlueprintFunctionLibrary::CallLoadMessage()
{
#if PLATFORM_HTML5
    EM_ASM(
        {
            console.log('Calling JS function loadMessage from C++');
            loadMessage();
        }
    );
#else
    UE_LOG(LogTemp, Warning, TEXT("loadMessage works only on HTML5 platform"));
#endif
}

void UBasedBlueprintFunctionLibrary::ConvertTimeToText(float Time, FString& OutMinutes, FString& OutSeconds, FString& OutMilliseconds)
{
    int32 TotalSeconds = static_cast<int32>(Time);
    int32 Minutes = TotalSeconds / 60;
    int32 Seconds = TotalSeconds % 60;

    float Remainder = FMath::Fmod(Time, 1.0f);
    int32 Milliseconds = FMath::FloorToInt(Remainder * 1000);

    auto FormatWithLeadingZero = [](int32 Value) -> FString {
        return (Value < 10) ? FString::Printf(TEXT("0%d"), Value) : FString::FromInt(Value);
    };

    OutMinutes = FormatWithLeadingZero(Minutes);
    OutSeconds = FormatWithLeadingZero(Seconds);
    OutMilliseconds = FormatWithLeadingZero(Milliseconds);
}

void UBasedBlueprintFunctionLibrary::FocusHTML()
{
#if PLATFORM_HTML5
    EM_ASM(
        {
            console.log('Calling JS function FocusCanvas from C++');
            FocusCanvas();
        }
    );
#else
    UE_LOG(LogTemp, Warning, TEXT("FocusCanvas works only on HTML5 platform"));
#endif
}

#if PLATFORM_HTML5
extern "C" EMSCRIPTEN_KEEPALIVE void MyAdCallbackFromJS(int32 LaunchCode)
{
    UE_LOG(LogTemp, Warning, TEXT("=== JS Called MyAdCallbackFromJS with Code: %d ==="), LaunchCode);

    UWorld* World = GEngine->GetWorldContexts()[0].World();
    if (!World) return;

    UClass* RewardClass = Cast<UClass>(StaticLoadObject(UClass::StaticClass(), nullptr, TEXT("/Game/Blueprints/Reward_Actor.Reward_Actor_C")));
    if (RewardClass)
    {
        AActor* Spawned = World->SpawnActor<AActor>(RewardClass, FVector(0, 0, 200), FRotator::ZeroRotator);
        if (Spawned)
        {
            static FName VarName("Launch_Code");
            UProperty* Prop = Spawned->GetClass()->FindPropertyByName(VarName);
            if (Prop && Prop->IsA(UIntProperty::StaticClass()))
            {
                UIntProperty* IntProp = Cast<UIntProperty>(Prop);
                if (IntProp)
                {
                    IntProp->SetPropertyValue_InContainer(Spawned, LaunchCode);
                    UE_LOG(LogTemp, Warning, TEXT("Launch_Code set to %d"), LaunchCode);
                }
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Property 'Launch_Code' not found or not int"));
            }
        }
    }
}

extern "C" EMSCRIPTEN_KEEPALIVE void SetInputModeGameOnly()
{
    UE_LOG(LogTemp, Warning, TEXT("=== JS Called SetInputModeGameOnly ==="));

    UWorld* World = GEngine->GetWorldContexts()[0].World();
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("World not found"));
        return;
    }

    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0);
    if (PlayerController)
    {
        // Создаём локальный объект структуры FInputModeGameOnly
        FInputModeGameOnly InputMode;
        PlayerController->SetInputMode(InputMode);
        PlayerController->bShowMouseCursor = false;

        UE_LOG(LogTemp, Warning, TEXT("Input Mode set to Game Only for PlayerController 0"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("PlayerController 0 not found"));
    }
}

extern "C" EMSCRIPTEN_KEEPALIVE void SpawnLanguageActor(int32 LangCode)
{
    UE_LOG(LogTemp, Warning, TEXT("=== JS Called SpawnLanguageActor with Code: %d ==="), LangCode);

    UWorld* World = GEngine->GetWorldContexts()[0].World();
    if (!World) return;

    UClass* LanguageClass = Cast<UClass>(StaticLoadObject(UClass::StaticClass(), nullptr, TEXT("/Game/Blueprints/Language_Actor.Language_Actor_C")));
    if (LanguageClass)
    {
        AActor* Spawned = World->SpawnActor<AActor>(LanguageClass, FVector(0, 0, 200), FRotator::ZeroRotator);
        if (Spawned)
        {
            static FName VarName("Lang_Code");
            UProperty* Prop = Spawned->GetClass()->FindPropertyByName(VarName);
            if (Prop && Prop->IsA(UIntProperty::StaticClass()))
            {
                UIntProperty* IntProp = Cast<UIntProperty>(Prop);
                if (IntProp)
                {
                    IntProp->SetPropertyValue_InContainer(Spawned, LangCode);
                    UE_LOG(LogTemp, Warning, TEXT("Lang_Code set to %d"), LangCode);
                }
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Property 'Lang_Code' not found or not int"));
            }
        }
    }
}

extern "C" EMSCRIPTEN_KEEPALIVE void SetPauseState(int32 Pause_State)
{
    // Получаем текущий мир
    UWorld* World = GEngine ? GEngine->GetWorldContexts()[0].World() : nullptr;
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("World not found!"));
        return;
    }

    // Получаем GameInstance
    UGameInstance* GameInstance = World->GetGameInstance();
    if (!GameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance not found!"));
        return;
    }

    // Проверяем, что это Blueprint GameInstance
    if (GameInstance->GetClass()->GetName().Contains(TEXT("Based_Game_Instance_C")))
    {
        // Ищем переменную Pause_State через Reflection API
        static FName VarName("Pause_State");
        UProperty* Prop = GameInstance->GetClass()->FindPropertyByName(VarName);
        if (Prop && Prop->IsA(UBoolProperty::StaticClass()))
        {
            UBoolProperty* BoolProp = Cast<UBoolProperty>(Prop);
            if (BoolProp)
            {
                BoolProp->SetPropertyValue_InContainer(GameInstance, Pause_State == 1);
                UE_LOG(LogTemp, Warning, TEXT("Pause_State set to: %s"), (Pause_State == 1 ? TEXT("true") : TEXT("false")));
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Property 'Pause_State' not found or not a boolean"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance is not Based_Game_Instance"));
    }
}


extern "C" EMSCRIPTEN_KEEPALIVE void LeavePagePause(int32 Page_Pause_State)
{
    // Получаем текущий мир
    UWorld* World = GEngine ? GEngine->GetWorldContexts()[0].World() : nullptr;
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("World not found!"));
        return;
    }

    // Получаем GameInstance
    UGameInstance* GameInstance = World->GetGameInstance();
    if (!GameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance not found!"));
        return;
    }

    // Проверяем, что это Blueprint GameInstance Based_Game_Instance
    if (GameInstance->GetClass()->GetName().Contains(TEXT("Based_Game_Instance_C")))
    {
        // Ищем переменную Page_Leave_State через Reflection API
        static FName VarName("Page_Leave_State");
        UProperty* Prop = GameInstance->GetClass()->FindPropertyByName(VarName);
        if (Prop && Prop->IsA(UBoolProperty::StaticClass()))
        {
            UBoolProperty* BoolProp = Cast<UBoolProperty>(Prop);
            if (BoolProp)
            {
                BoolProp->SetPropertyValue_InContainer(GameInstance, Page_Pause_State == 1);
                UE_LOG(LogTemp, Warning, TEXT("Page_Leave_State set to: %s"), (Page_Pause_State == 1 ? TEXT("true") : TEXT("false")));
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Property 'Page_Leave_State' not found or not a boolean"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance is not Based_Game_Instance"));
    }
}

extern "C" EMSCRIPTEN_KEEPALIVE void OnKeyProxyFromJS(int32 KeyCode)
{
    if (!GEngine) return;

    UWorld* World = GEngine->GetWorldContexts()[0].World();
    if (!World) return;

    APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
    if (!PC) return;

    APawn* Pawn = PC->GetPawn();
    if (!Pawn) return;

    // Проверка на каст к Blueprint классу Main_Character
    if (Pawn->GetClass()->GetName().Contains(TEXT("Main_Character_C")))
    {
        // Вызов Blueprint Event "JS_Input" с параметром Key_Code
        static FName FunctionName(TEXT("JS_Input"));
        UFunction* Func = Pawn->FindFunction(FunctionName);
        if (Func)
        {
            struct
            {
                int32 Key_Code;
            } Params;

            Params.Key_Code = KeyCode;

            Pawn->ProcessEvent(Func, &Params);
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("JS_Input function not found on Pawn"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Pawn is not Main_Character_C"));
    }
}



#endif

