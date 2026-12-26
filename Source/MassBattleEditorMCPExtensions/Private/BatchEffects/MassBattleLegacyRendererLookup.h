#pragma once

#include "Rendering/MassBattleFxRenderer.h"
#include "Subsystems/MassBattleSubsystem.h"

// Legacy demo maps only specify a tag. A tag shared by two classes is ambiguous.
inline AMassBattleFxRenderer* FindDemoFxRenderer(UMassBattleSubsystem& Battle, int32 Tag, const TCHAR* ClassPath = nullptr)
{
	AMassBattleFxRenderer* Found = nullptr;
	for (const auto& Pair : Battle.FxRenderers)
	{
		AMassBattleFxRenderer* Renderer = Pair.Value.Get();
		if (!IsValid(Renderer)) continue;
		if (ClassPath)
		{
			if (Renderer->GetClass()->GetPathName() == ClassPath) return Renderer;
			continue;
		}
		if (Renderer->SubType.Index != Tag) continue;
		if (Found) return nullptr;
		Found = Renderer;
	}
	return Found;
}
