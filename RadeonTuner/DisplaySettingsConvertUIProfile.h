#pragma once
#include "pch.h"
#include "MainPage.h"
#include "MainVariables.h"

namespace winrt::RadeonTuner::implementation
{
	bool MainPage::DisplaySettings_Convert_ToUI_Profile(DisplaySettings displaySettings, AdlSettingGet settingType)
	{
		try
		{
			//HDR Enabled
			if (displaySettings.HdrEnabled.Get(settingType).has_value())
			{
				toggleswitch_Display_HdrEnabled().IsOn(displaySettings.HdrEnabled.Get(settingType).value());
			}

			//HDR Profile Type
			if (displaySettings.HdrProfileType.Get(settingType).has_value())
			{
				combobox_Display_HdrProfileType().SelectedIndex(displaySettings.HdrProfileType.Get(settingType).value());
			}

			//FreeSync Mode
			if (displaySettings.FreeSyncMode.Get(settingType).has_value())
			{
				combobox_Display_FreeSyncMode().SelectedIndex(displaySettings.FreeSyncMode.Get(settingType).value());
			}

			//Virtual Super Resolution
			if (displaySettings.VsrEnabled.Get(settingType).has_value())
			{
				toggleswitch_Display_VSR().IsOn(displaySettings.VsrEnabled.Get(settingType).value());
			}

			//Gpu Scaling
			if (displaySettings.GpuScalingEnabled.Get(settingType).has_value())
			{
				toggleswitch_Display_GpuScaling().IsOn(displaySettings.GpuScalingEnabled.Get(settingType).value());
			}

			//Integer Scaling
			if (displaySettings.IntegerScalingEnabled.Get(settingType).has_value())
			{
				toggleswitch_Display_IntegerScaling().IsOn(displaySettings.IntegerScalingEnabled.Get(settingType).value());
			}

			//Scaling Mode
			if (displaySettings.ScalingMode.Get(settingType).has_value())
			{
				combobox_Display_ScalingMode().SelectedIndex(displaySettings.ScalingMode.Get(settingType).value());
			}

			//Color Depth
			if (displaySettings.ColorDepth.Get(settingType).has_value())
			{
				combobox_Display_ColorDepth().SelectedIndex(displaySettings.ColorDepth.Get(settingType).value());
			}

			//Pixel Format
			if (displaySettings.PixelFormat.Get(settingType).has_value())
			{
				combobox_Display_PixelFormat().SelectedIndex(displaySettings.PixelFormat.Get(settingType).value());
			}

			//Color Enhancement
			if (displaySettings.ColorEnhancement.Get(settingType).has_value())
			{
				combobox_Display_DisplayColorEnhancement().SelectedIndex(displaySettings.ColorEnhancement.Get(settingType).value());
			}

			//Color Temperature Control
			if (displaySettings.ColorTemperatureControl.Get(settingType).has_value())
			{
				toggleswitch_Display_ColorTemperature_Control().IsOn(displaySettings.ColorTemperatureControl.Get(settingType).value());
				textbox_Display_ColorTemperature_Kelvin().IsEnabled(displaySettings.ColorTemperatureControl.Get(settingType).value());
				slider_Display_ColorTemperature_Kelvin().IsEnabled(displaySettings.ColorTemperatureControl.Get(settingType).value());
			}

			//Color Temperature Kelvin
			if (displaySettings.ColorTemperatureKelvin.Get(settingType).has_value())
			{
				slider_Display_ColorTemperature_Kelvin().Value(displaySettings.ColorTemperatureKelvin.Get(settingType).value());
			}

			//Color Brightness
			if (displaySettings.Brightness.Get(settingType).has_value())
			{
				slider_Display_Brightness().Value(displaySettings.Brightness.Get(settingType).value());
			}

			//Color Contrast
			if (displaySettings.Contrast.Get(settingType).has_value())
			{
				slider_Display_Contrast().Value(displaySettings.Contrast.Get(settingType).value());
			}

			//Color Saturation
			if (displaySettings.Saturation.Get(settingType).has_value())
			{
				slider_Display_Saturation().Value(displaySettings.Saturation.Get(settingType).value());
			}

			//Color Hue
			if (displaySettings.Hue.Get(settingType).has_value())
			{
				slider_Display_Hue().Value(displaySettings.Hue.Get(settingType).value());
			}

			//Color Gamma Control
			if (displaySettings.GammaControl.Get(settingType).has_value())
			{
				//Get setting
				bool settingValue = displaySettings.GammaControl.Get(settingType).value();

				//Set setting value
				toggleswitch_Display_GammaControl().IsOn(settingValue);

				//Enable or disable interface
				textbox_Display_GammaBase().IsEnabled(settingValue);
				slider_Display_GammaBase().IsEnabled(settingValue);
				textbox_Display_GammaRed().IsEnabled(settingValue);
				slider_Display_GammaRed().IsEnabled(settingValue);
				textbox_Display_GammaGreen().IsEnabled(settingValue);
				slider_Display_GammaGreen().IsEnabled(settingValue);
				textbox_Display_GammaBlue().IsEnabled(settingValue);
				slider_Display_GammaBlue().IsEnabled(settingValue);

				//Set hint value
				textblock_Display_GammaControl_Value().Text(settingValue ? L"Enabled" : L"Disabled");
			}

			//Color Gamma Base
			if (displaySettings.GammaBase.Get(settingType).has_value())
			{
				//Set interface
				if (displaySettings.GammaBase.Minimum.has_value())
				{
					slider_Display_GammaBase().Minimum(displaySettings.GammaBase.Minimum.value());
					slider_Display_GammaBase().Maximum(displaySettings.GammaBase.Maximum.value());
					slider_Display_GammaBase().StepFrequency(displaySettings.GammaBase.Step.value());
					slider_Display_GammaBase().SmallChange(displaySettings.GammaBase.Step.value());
				}

				//Get setting
				float valueFloat = displaySettings.GammaBase.Get(settingType).value();

				//Set setting value
				slider_Display_GammaBase().Value(valueFloat);

				//Set hint value
				std::wstring valueHint = float_to_wstring(valueFloat, 2);
				textblock_Display_GammaBase_Value().Text(valueHint);
			}

			//Color Gamma Red
			if (displaySettings.GammaRed.Get(settingType).has_value())
			{
				//Set interface
				if (displaySettings.GammaRed.Minimum.has_value())
				{
					slider_Display_GammaRed().Minimum(displaySettings.GammaRed.Minimum.value());
					slider_Display_GammaRed().Maximum(displaySettings.GammaRed.Maximum.value());
					slider_Display_GammaRed().StepFrequency(displaySettings.GammaRed.Step.value());
					slider_Display_GammaRed().SmallChange(displaySettings.GammaRed.Step.value());
				}

				//Get setting
				float valueFloat = displaySettings.GammaRed.Get(settingType).value();

				//Set setting value
				slider_Display_GammaRed().Value(valueFloat);

				//Set hint value
				std::wstring valueHint = float_to_wstring(valueFloat, 2);
				textblock_Display_GammaRed_Value().Text(valueHint);
			}

			//Color Gamma Green
			if (displaySettings.GammaGreen.Get(settingType).has_value())
			{
				//Set interface
				if (displaySettings.GammaGreen.Minimum.has_value())
				{
					slider_Display_GammaGreen().Minimum(displaySettings.GammaGreen.Minimum.value());
					slider_Display_GammaGreen().Maximum(displaySettings.GammaGreen.Maximum.value());
					slider_Display_GammaGreen().StepFrequency(displaySettings.GammaGreen.Step.value());
					slider_Display_GammaGreen().SmallChange(displaySettings.GammaGreen.Step.value());
				}

				//Get setting
				float valueFloat = displaySettings.GammaGreen.Get(settingType).value();

				//Set setting value
				slider_Display_GammaGreen().Value(valueFloat);

				//Set hint value
				std::wstring valueHint = float_to_wstring(valueFloat, 2);
				textblock_Display_GammaGreen_Value().Text(valueHint);
			}

			//Color Gamma Blue
			if (displaySettings.GammaBlue.Get(settingType).has_value())
			{
				//Set interface
				if (displaySettings.GammaBlue.Minimum.has_value())
				{
					slider_Display_GammaBlue().Minimum(displaySettings.GammaBlue.Minimum.value());
					slider_Display_GammaBlue().Maximum(displaySettings.GammaBlue.Maximum.value());
					slider_Display_GammaBlue().StepFrequency(displaySettings.GammaBlue.Step.value());
					slider_Display_GammaBlue().SmallChange(displaySettings.GammaBlue.Step.value());
				}

				//Get setting
				float valueFloat = displaySettings.GammaBlue.Get(settingType).value();

				//Set setting value
				slider_Display_GammaBlue().Value(valueFloat);

				//Set hint value
				std::wstring valueHint = float_to_wstring(valueFloat, 2);
				textblock_Display_GammaBlue_Value().Text(valueHint);
			}

			//Color Deficiency Correction Control
			if (displaySettings.CVDCControl.Get(settingType).has_value())
			{
				//Get setting
				bool settingValue = displaySettings.CVDCControl.Get(settingType).value();

				//Set setting value
				toggleswitch_Display_CVDC_Control().IsOn(settingValue);

				//Enable or disable interface
				textbox_Display_Protanopia().IsEnabled(settingValue);
				slider_Display_Protanopia().IsEnabled(settingValue);
				textbox_Display_Deuteranopia().IsEnabled(settingValue);
				slider_Display_Deuteranopia().IsEnabled(settingValue);
				textbox_Display_Tritanopia().IsEnabled(settingValue);
				slider_Display_Tritanopia().IsEnabled(settingValue);
			}

			//Color Deficiency Correction Protanopia
			if (displaySettings.CVDCProtanopia.Get(settingType).has_value())
			{
				slider_Display_Protanopia().Value(displaySettings.CVDCProtanopia.Get(settingType).value());
			}

			//Color Deficiency Correction Deuteranopia
			if (displaySettings.CVDCDeuteranopia.Get(settingType).has_value())
			{
				slider_Display_Deuteranopia().Value(displaySettings.CVDCDeuteranopia.Get(settingType).value());
			}

			//Color Deficiency Correction Tritanopia
			if (displaySettings.CVDCTritanopia.Get(settingType).has_value())
			{
				slider_Display_Tritanopia().Value(displaySettings.CVDCTritanopia.Get(settingType).value());
			}

			//Vari-Bright Enabled
			if (displaySettings.VariBrightEnabled.Get(settingType).has_value())
			{
				toggleswitch_Display_VariBright().IsOn(displaySettings.VariBrightEnabled.Get(settingType).value());
				combobox_Display_VariBright_Level().IsEnabled(displaySettings.VariBrightEnabled.Get(settingType).value());
			}

			//Vari-Bright Level
			if (displaySettings.VariBrightLevel.Get(settingType).has_value())
			{
				combobox_Display_VariBright_Level().SelectedIndex(displaySettings.VariBrightLevel.Get(settingType).value());
			}

			//HDCP Support
			if (displaySettings.HDCPEnabled.Get(settingType).has_value())
			{
				toggleswitch_Display_HDCPSupport().IsOn(displaySettings.HDCPEnabled.Get(settingType).value());
			}

			//Automatic Eyefinity
			if (displaySettings.EyefinityAutomatic.Get(settingType).has_value())
			{
				bool settingValue = displaySettings.EyefinityAutomatic.Get(settingType).value();
				toggleswitch_Eyefinity_Automatic().IsOn(settingValue);
				textblock_Eyefinity_Automatic_Value().Text(settingValue ? L"Enabled" : L"Disabled");
			}
			else
			{
				textblock_Eyefinity_Automatic_Value().Text(L"Disabled");
			}

			//Return result
			AVDebugWriteLine(L"Display settings applied to interface (Profile)");
			return true;
		}
		catch (...)
		{
			//Return result
			AVDebugWriteLine(L"Failed applying display settings to interface (Profile)");
			return false;
		}
	}
}