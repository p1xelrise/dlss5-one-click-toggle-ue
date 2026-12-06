#include "DLSSToggleSettings.h"

UDLSSToggleSettings::UDLSSToggleSettings()
{
	// DLSS5ForUE5 (community plugin, Neural Rendering) master switch.
	FDLSSToggleCVar DLSS5;
	DLSS5.Name = TEXT("r.DLSS5.Enable");
	CVars.Add(DLSS5);

	// NVIDIA's official DLSS plugin (Super Resolution / DLAA / Ray Reconstruction).
	FDLSSToggleCVar NGX;
	NGX.Name = TEXT("r.NGX.DLSS.Enable");
	FallbackCVars.Add(NGX);
}
