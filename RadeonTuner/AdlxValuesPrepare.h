#pragma once
#include "pch.h"
#include "MainPage.h"
#include "MainVariables.h"
#include "DisplayDetailsIdl.h"

namespace winrt::RadeonTuner::implementation
{
	void MainPage::AdlxValuesPrepare()
	{
		try
		{
			//List all scaling mode
			{
				auto itemCollection = combobox_Display_ScalingMode().Items();
				UINT appendCount = ADLX_SCALE_MODE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_SCALE_MODE_STRING[i]));
				}
			}

			//List all color depth
			{
				auto itemCollection = combobox_Display_ColorDepth().Items();
				UINT appendCount = ADLX_COLOR_DEPTH_STRING.size();
				for (UINT i = 1; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_COLOR_DEPTH_STRING[i]));
				}
			}

			//List all pixel format
			{
				auto itemCollection = combobox_Display_PixelFormat().Items();
				UINT appendCount = ADLX_PIXEL_FORMAT_STRING.size();
				for (UINT i = 1; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_PIXEL_FORMAT_STRING[i]));
				}
			}

			//List all display color enhancement
			{
				auto itemCollection = combobox_Display_DisplayColorEnhancement().Items();
				UINT appendCount = ADLX_SCE_PROFILE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_SCE_PROFILE_STRING[i]));
				}
			}

			//List all vari-bright level
			{
				auto itemCollection = combobox_Display_VariBright_Level().Items();
				UINT appendCount = ADLX_VARIBRIGHT_LEVEL_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_VARIBRIGHT_LEVEL_STRING[i]));
				}
			}

			//List all vertical sync
			{
				auto itemCollection = combobox_VerticalSync().Items();
				UINT appendCount = ADLX_WAIT_FOR_VERTICAL_REFRESH_MODE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_WAIT_FOR_VERTICAL_REFRESH_MODE_STRING[i]));
				}
			}

			//List all anti-aliasing method
			{
				auto itemCollection = combobox_AntiAliasingMethod().Items();
				UINT appendCount = ADLX_ANTI_ALIASING_METHOD_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_ANTI_ALIASING_METHOD_STRING[i]));
				}
			}

			//List all anti-aliasing level
			{
				auto itemCollection = combobox_AntiAliasingLevel().Items();
				UINT appendCount = ADLX_ANTI_ALIASING_LEVEL_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_ANTI_ALIASING_LEVEL_STRING[i]));
				}
			}

			//List all anisotropic texture filtering override
			{
				auto itemCollection = combobox_AnisotropicTextureFiltering().Items();
				UINT appendCount = ADLX_ANISOTROPIC_FILTERING_LEVEL_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_ANISOTROPIC_FILTERING_LEVEL_STRING[i]));
				}
			}

			//List all tessellation mode
			{
				auto itemCollection = combobox_Tessellation_Mode().Items();
				UINT appendCount = ADLX_TESSELLATION_MODE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_TESSELLATION_MODE_STRING[i]));
				}
			}

			//List all tessellation level
			{
				auto itemCollection = combobox_Tessellation_Level().Items();
				UINT appendCount = ADLX_TESSELLATION_LEVEL_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_TESSELLATION_LEVEL_STRING[i]));
				}
			}

			//List all memory timing
			//Fix only load available timings
			{
				auto itemCollection = combobox_Memory_Timing().Items();
				UINT appendCount = ADLX_MEMORYTIMING_DESCRIPTION_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_MEMORYTIMING_DESCRIPTION_STRING[i]));
				}
			}

			//List all memory ecc modes
			{
				auto itemCollection = combobox_Memory_Ecc().Items();
				UINT appendCount = ADLX_MEMORYECC_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_MEMORYECC_STRING[i]));
				}
			}

			//List all texture filtering qualities
			{
				auto itemCollection = combobox_TextureFilteringQuality().Items();
				UINT appendCount = REGISTRY_TEXTURE_FILTERING_QUALITY_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(REGISTRY_TEXTURE_FILTERING_QUALITY_STRING[i]));
				}
			}

			//List all fsr multi frame generation ratios
			{
				auto itemCollection = combobox_FsrMultiFrameGenerationRatio().Items();
				UINT appendCount = ADL_FSR_MULTIFRAMEGEN_RATIO.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_FSR_MULTIFRAMEGEN_RATIO[i]));
				}
			}

			//List all Display orientations
			{
				auto itemCollection = combobox_Display_Orientation().Items();
				UINT appendCount = ADL_DISPLAY_ORIENTATIONS.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_DISPLAY_ORIENTATIONS[i]));
				}
			}

			//List all Eyefinity orientations
			{
				auto itemCollection = combobox_EyefinityMonitorOrientation().Items();
				UINT appendCount = ADL_DISPLAY_ORIENTATIONS.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_DISPLAY_ORIENTATIONS[i]));
				}
			}

			//List all fluid motion algorithm modes
			{
				auto itemCollection = combobox_FrameGenAlgorithm().Items();
				UINT appendCount = REGISTRY_FRAMEGEN_ALGORITHM_MODE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(REGISTRY_FRAMEGEN_ALGORITHM_MODE_STRING[i]));
				}
			}

			//List all Radeon Boost Algorithm modes
			{
				auto itemCollection = combobox_RadeonBoost_Algorithm().Items();
				UINT appendCount = ADL_BOOST2_ALGORITHM_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_BOOST2_ALGORITHM_STRING[i]));
				}
			}

			//List all Radeon Boost Performance modes
			{
				auto itemCollection = combobox_RadeonBoost_Performance().Items();
				UINT appendCount = ADL_BOOST_PERFORMANCE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_BOOST_PERFORMANCE_STRING[i]));
				}
			}

			//List all FreeSync modes
			{
				auto itemCollection = combobox_Display_FreeSyncMode().Items();
				UINT appendCount = ADL_FREESYNC_MODE.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_FREESYNC_MODE[i]));
				}
			}

			//List all Custom Resolution presentation
			{
				auto itemCollection = combobox_CustomResolution_Presentation().Items();
				UINT appendCount = ADLX_DISPLAY_SCAN_TYPE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_DISPLAY_SCAN_TYPE_STRING[i]));
				}
			}

			//List all Custom Resolution timing standard
			{
				auto itemCollection = combobox_CustomResolution_TimingStandard().Items();
				UINT appendCount = ADLX_TIMING_STANDARD_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_TIMING_STANDARD_STRING[i]));
				}
			}

			//List all Custom Resolution timing polarity
			{
				auto itemCollection = combobox_TimingPolarity_Horizontal().Items();
				UINT appendCount = ADLX_DISPLAY_TIMING_POLARITY_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_DISPLAY_TIMING_POLARITY_STRING[i]));
				}
			}
			{
				auto itemCollection = combobox_TimingPolarity_Vertical().Items();
				UINT appendCount = ADLX_DISPLAY_TIMING_POLARITY_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADLX_DISPLAY_TIMING_POLARITY_STRING[i]));
				}
			}

			//List all theme color style
			{
				auto itemCollection = combobox_ThemeStyle().Items();
				UINT appendCount = RADT_THEME_STYLE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(RADT_THEME_STYLE_STRING[i]));
				}
			}

			//List all fan control modes
			{
				auto itemCollection = combobox_FanControlMode().Items();
				UINT appendCount = ADL_FANCONTROL_MODES_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_FANCONTROL_MODES_STRING[i]));
				}
			}

			//List all fan ranged curves
			{
				auto itemCollection = combobox_FanRangedCurve().Items();
				UINT appendCount = ADL_FANRANGED_MODES_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_FANRANGED_MODES_STRING[i]));
				}
			}

			//List all HDR Profile Types
			{
				auto itemCollection = combobox_Display_HdrProfileType().Items();
				UINT appendCount = ADL_HDR_TYPE_PREFERENCE_STRING.size();
				for (UINT i = 0; i < appendCount; i++)
				{
					itemCollection.Append(box_value(ADL_HDR_TYPE_PREFERENCE_STRING[i]));
				}
			}

			//Set result
			AVDebugWriteLine("ADL values prepared.");
		}
		catch (...)
		{
			//Set result
			AVDebugWriteLine("ADL values preparation failed.");
		}
	}
}