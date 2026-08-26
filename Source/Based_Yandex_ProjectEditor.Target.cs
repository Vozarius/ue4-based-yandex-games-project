// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class Based_Yandex_ProjectEditorTarget : TargetRules
{
	public Based_Yandex_ProjectEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;

		ExtraModuleNames.AddRange( new string[] { "Based_Yandex_Project" } );
	}
}
