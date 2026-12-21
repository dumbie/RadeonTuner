#pragma once
#include "pch.h"
#include "MainPage.h"
#include "MainVariables.h"

namespace winrt::RadeonTuner::implementation
{
	bool MainPage::TuningFanSettings_Convert_ToUI_Adl(TuningFanSettings tuningFanSettings, AdlSettingGet settingType)
	{
		try
		{
			//Gpu Core Minimum
			if (tuningFanSettings.CoreMin.Support && tuningFanSettings.CoreMin.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.CoreMin.Minimum.has_value())
				{
					slider_Core_Min().Minimum(tuningFanSettings.CoreMin.Minimum.value());
					slider_Core_Min().Maximum(tuningFanSettings.CoreMin.Maximum.value());
					slider_Core_Min().StepFrequency(tuningFanSettings.CoreMin.Step.value());
					slider_Core_Min().SmallChange(tuningFanSettings.CoreMin.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.CoreMin.Get(settingType, true).value();

				//Set setting value
				slider_Core_Min().Value(valueInt);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt) + L"MHz";
				textblock_Core_Min_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Core_Min().IsEnabled(true);
				slider_Core_Min().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Core_Min_Value().Text(L"");

				//Enable or disable interface
				textbox_Core_Min().IsEnabled(false);
				slider_Core_Min().IsEnabled(false);
			}

			//Gpu Core Maximum
			if (tuningFanSettings.CoreMax.Support && tuningFanSettings.CoreMax.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.CoreMax.Minimum.has_value())
				{
					slider_Core_Max().Minimum(tuningFanSettings.CoreMax.Minimum.value());
					slider_Core_Max().Maximum(tuningFanSettings.CoreMax.Maximum.value());
					slider_Core_Max().StepFrequency(tuningFanSettings.CoreMax.Step.value());
					slider_Core_Max().SmallChange(tuningFanSettings.CoreMax.Step.value());

					//Check if value is offset (RDNA4+)
					if (tuningFanSettings.CoreMax.Minimum.value() < 0)
					{
						textblock_Core_Max().Text(L"Maximum Frequency Offset");
					}
					else
					{
						textblock_Core_Max().Text(L"Maximum Frequency");
					}
				}

				//Get setting
				int valueInt = tuningFanSettings.CoreMax.Get(settingType, true).value();

				//Set setting value
				slider_Core_Max().Value(valueInt);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt) + L"MHz";
				textblock_Core_Max_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Core_Max().IsEnabled(true);
				slider_Core_Max().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Core_Max_Value().Text(L"");

				//Enable or disable interface
				textbox_Core_Max().IsEnabled(false);
				slider_Core_Max().IsEnabled(false);
			}

			//Memory Timing
			if (tuningFanSettings.MemoryTiming.Support && tuningFanSettings.MemoryTiming.Get(settingType, true).has_value())
			{
				//Get setting
				int valueInt = tuningFanSettings.MemoryTiming.Get(settingType, true).value();

				//Set setting value
				combobox_Memory_Timing().SelectedIndex(valueInt);

				//Set hint value
				std::wstring valueHint = ADLX_MEMORYTIMING_DESCRIPTION_STRING[valueInt];
				textblock_Memory_Timing_Value().Text(valueHint);

				//Enable or disable interface
				combobox_Memory_Timing().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Memory_Timing_Value().Text(L"");

				//Enable or disable interface
				combobox_Memory_Timing().IsEnabled(false);
			}

			//Memory ECC / EDC
			if (tuningFanSettings.MemoryEcc.Support && tuningFanSettings.MemoryEcc.Get(settingType, true).has_value())
			{
				//Get setting
				int valueInt = tuningFanSettings.MemoryEcc.Get(settingType, true).value();

				//Set setting value
				combobox_Memory_Ecc().SelectedIndex(valueInt);

				//Set hint value
				std::wstring valueHint = ADLX_MEMORYECC_STRING[valueInt];
				textblock_Memory_Ecc_Value().Text(valueHint);

				//Enable or disable interface
				combobox_Memory_Ecc().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Memory_Ecc_Value().Text(L"");

				//Enable or disable interface
				combobox_Memory_Ecc().IsEnabled(false);
			}

			//Memory Frequency
			if (tuningFanSettings.MemoryMax.Support && tuningFanSettings.MemoryMax.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.MemoryMax.Minimum.has_value())
				{
					slider_Memory_Max().Minimum(tuningFanSettings.MemoryMax.Minimum.value());
					slider_Memory_Max().Maximum(tuningFanSettings.MemoryMax.Maximum.value());
					slider_Memory_Max().StepFrequency(tuningFanSettings.MemoryMax.Step.value());
					slider_Memory_Max().SmallChange(tuningFanSettings.MemoryMax.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.MemoryMax.Get(settingType, true).value();

				//Set setting value
				slider_Memory_Max().Value(valueInt);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt) + L"MTs";
				textblock_Memory_Max_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Memory_Max().IsEnabled(true);
				slider_Memory_Max().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Memory_Max_Value().Text(L"");

				//Enable or disable interface
				textbox_Memory_Max().IsEnabled(false);
				slider_Memory_Max().IsEnabled(false);
			}

			//Power Limit
			if (tuningFanSettings.PowerLimit.Support && tuningFanSettings.PowerLimit.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.PowerLimit.Minimum.has_value())
				{
					slider_Power_Limit().Minimum(tuningFanSettings.PowerLimit.Minimum.value());
					slider_Power_Limit().Maximum(tuningFanSettings.PowerLimit.Maximum.value());
					slider_Power_Limit().StepFrequency(tuningFanSettings.PowerLimit.Step.value());
					slider_Power_Limit().SmallChange(tuningFanSettings.PowerLimit.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.PowerLimit.Get(settingType, true).value();

				//Set setting value
				slider_Power_Limit().Value(valueInt);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt) + L"%";
				textblock_Power_Limit_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Power_Limit().IsEnabled(true);
				slider_Power_Limit().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Power_Limit_Value().Text(L"");

				//Enable or disable interface
				textbox_Power_Limit().IsEnabled(false);
				slider_Power_Limit().IsEnabled(false);
			}

			//Power Voltage
			if (tuningFanSettings.PowerVoltage.Support && tuningFanSettings.PowerVoltage.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.PowerVoltage.Minimum.has_value())
				{
					slider_Power_Voltage().Minimum(tuningFanSettings.PowerVoltage.Minimum.value());
					slider_Power_Voltage().Maximum(tuningFanSettings.PowerVoltage.Maximum.value());
					slider_Power_Voltage().StepFrequency(tuningFanSettings.PowerVoltage.Step.value());
					slider_Power_Voltage().SmallChange(tuningFanSettings.PowerVoltage.Step.value());

					//Check if value is offset (RDNA4+)
					if (tuningFanSettings.PowerVoltage.Minimum.value() < 0)
					{
						textblock_Power_Voltage().Text(L"Voltage Offset");
					}
					else
					{
						textblock_Power_Voltage().Text(L"Voltage");
					}
				}

				//Get setting
				int valueInt = tuningFanSettings.PowerVoltage.Get(settingType, true).value();

				//Set setting value
				slider_Power_Voltage().Value(valueInt);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt) + L"mV";
				textblock_Power_Voltage_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Power_Voltage().IsEnabled(true);
				slider_Power_Voltage().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Power_Voltage_Value().Text(L"");

				//Enable or disable interface
				textbox_Power_Voltage().IsEnabled(false);
				slider_Power_Voltage().IsEnabled(false);
			}

			//Power Voltage Curve
			if (tuningFanSettings.PowerVoltage1.Support && tuningFanSettings.PowerVoltage1.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.PowerVoltage1.Minimum.has_value())
				{
					slider_Power_Voltage1().Minimum(tuningFanSettings.PowerVoltage1.Minimum.value());
					slider_Power_Voltage1().Maximum(tuningFanSettings.PowerVoltage1.Maximum.value());
					slider_Power_Voltage1().StepFrequency(tuningFanSettings.PowerVoltage1.Step.value());
					slider_Power_Voltage1().SmallChange(tuningFanSettings.PowerVoltage1.Step.value());
				}
				if (tuningFanSettings.PowerVoltage2.Minimum.has_value())
				{
					slider_Power_Voltage2().Minimum(tuningFanSettings.PowerVoltage2.Minimum.value());
					slider_Power_Voltage2().Maximum(tuningFanSettings.PowerVoltage2.Maximum.value());
					slider_Power_Voltage2().StepFrequency(tuningFanSettings.PowerVoltage2.Step.value());
					slider_Power_Voltage2().SmallChange(tuningFanSettings.PowerVoltage2.Step.value());
				}
				if (tuningFanSettings.PowerVoltage3.Minimum.has_value())
				{
					slider_Power_Voltage3().Minimum(tuningFanSettings.PowerVoltage3.Minimum.value());
					slider_Power_Voltage3().Maximum(tuningFanSettings.PowerVoltage3.Maximum.value());
					slider_Power_Voltage3().StepFrequency(tuningFanSettings.PowerVoltage3.Step.value());
					slider_Power_Voltage3().SmallChange(tuningFanSettings.PowerVoltage3.Step.value());
				}

				//Get setting
				int valueInt1 = tuningFanSettings.PowerVoltage1.Get(settingType, true).value();
				int valueInt2 = tuningFanSettings.PowerVoltage2.Get(settingType, true).value();
				int valueInt3 = tuningFanSettings.PowerVoltage3.Get(settingType, true).value();

				//Set setting value
				slider_Power_Voltage1().Value(valueInt1);
				slider_Power_Voltage2().Value(valueInt2);
				slider_Power_Voltage3().Value(valueInt3);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt1) + L" / " + number_to_wstring(valueInt2) + L" / " + number_to_wstring(valueInt3) + L"mV";
				textblock_Power_VoltageCurve_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Power_Voltage1().IsEnabled(true);
				textbox_Power_Voltage2().IsEnabled(true);
				textbox_Power_Voltage3().IsEnabled(true);
				slider_Power_Voltage1().IsEnabled(true);
				slider_Power_Voltage2().IsEnabled(true);
				slider_Power_Voltage3().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Power_VoltageCurve_Value().Text(L"");

				//Enable or disable interface
				textbox_Power_Voltage1().IsEnabled(false);
				textbox_Power_Voltage2().IsEnabled(false);
				textbox_Power_Voltage3().IsEnabled(false);
				slider_Power_Voltage1().IsEnabled(false);
				slider_Power_Voltage2().IsEnabled(false);
				slider_Power_Voltage3().IsEnabled(false);
			}

			//Power TDC
			if (tuningFanSettings.PowerTDC.Support && tuningFanSettings.PowerTDC.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.PowerTDC.Minimum.has_value())
				{
					slider_Power_TDC().Minimum(tuningFanSettings.PowerTDC.Minimum.value());
					slider_Power_TDC().Maximum(tuningFanSettings.PowerTDC.Maximum.value());
					slider_Power_TDC().StepFrequency(tuningFanSettings.PowerTDC.Step.value());
					slider_Power_TDC().SmallChange(tuningFanSettings.PowerTDC.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.PowerTDC.Get(settingType, true).value();

				//Set setting value
				slider_Power_TDC().Value(valueInt);

				//Set hint value
				std::wstring valueHint = number_to_wstring(valueInt) + L"%";
				textblock_Power_TDC_Value().Text(valueHint);

				//Enable or disable interface
				textbox_Power_TDC().IsEnabled(true);
				slider_Power_TDC().IsEnabled(true);
			}
			else
			{
				//Set hint value
				textblock_Power_TDC_Value().Text(L"");

				//Enable or disable interface
				textbox_Power_TDC().IsEnabled(false);
				slider_Power_TDC().IsEnabled(false);
			}

			//Fan Zero RPM
			if (tuningFanSettings.FanZeroRpm.Support && tuningFanSettings.FanZeroRpm.Get(settingType, true).has_value())
			{
				//Get setting
				bool valueBool = tuningFanSettings.FanZeroRpm.Get(settingType, true).value();

				//Set setting value
				toggleswitch_Fan_Zero_Rpm().IsOn(valueBool);

				//Set hint value
				textblock_Fan_Zero_Rpm_Value().Text(valueBool ? L"Enabled" : L"Disabled");

				//Show or hide Zero RPM line
				grid_Fan_Zero_Rpm_Line_Gpu().Visibility(valueBool ? Visibility::Visible : Visibility::Collapsed);

				//Enable or disable interface
				toggleswitch_Fan_Zero_Rpm().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				toggleswitch_Fan_Zero_Rpm().IsEnabled(false);
			}

			//Fan Speed 0
			if (tuningFanSettings.FanSpeed0.Support && tuningFanSettings.FanSpeed0.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeed0.Minimum.has_value())
				{
					slider_Fan_Speed_0().Minimum(tuningFanSettings.FanSpeed0.Minimum.value());
					slider_Fan_Speed_0().Maximum(tuningFanSettings.FanSpeed0.Maximum.value());
					slider_Fan_Speed_0().StepFrequency(tuningFanSettings.FanSpeed0.Step.value());
					slider_Fan_Speed_0().SmallChange(tuningFanSettings.FanSpeed0.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeed0.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_0().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_0_Speed_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_0().IsEnabled(true);
				slider_Fan_Speed_0().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_0().IsEnabled(false);
				slider_Fan_Speed_0().IsEnabled(false);
			}

			//Fan Temperature 0
			if (tuningFanSettings.FanTemp0.Support && tuningFanSettings.FanTemp0.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanTemp0.Minimum.has_value())
				{
					slider_Fan_Temp_0().Minimum(tuningFanSettings.FanTemp0.Minimum.value());
					slider_Fan_Temp_0().Maximum(tuningFanSettings.FanTemp0.Maximum.value());
					slider_Fan_Temp_0().StepFrequency(tuningFanSettings.FanTemp0.Step.value());
					slider_Fan_Temp_0().SmallChange(tuningFanSettings.FanTemp0.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanTemp0.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Temp_0().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_0_Temp_Value().Text(number_to_wstring(valueInt) + L"°C");

				//Enable or disable interface
				textbox_Fan_Temp_0().IsEnabled(true);
				slider_Fan_Temp_0().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Temp_0().IsEnabled(false);
				slider_Fan_Temp_0().IsEnabled(false);
			}

			//Fan Speed 1
			if (tuningFanSettings.FanSpeed1.Support && tuningFanSettings.FanSpeed1.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeed1.Minimum.has_value())
				{
					slider_Fan_Speed_1().Minimum(tuningFanSettings.FanSpeed1.Minimum.value());
					slider_Fan_Speed_1().Maximum(tuningFanSettings.FanSpeed1.Maximum.value());
					slider_Fan_Speed_1().StepFrequency(tuningFanSettings.FanSpeed1.Step.value());
					slider_Fan_Speed_1().SmallChange(tuningFanSettings.FanSpeed1.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeed1.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_1().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_1_Speed_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_1().IsEnabled(true);
				slider_Fan_Speed_1().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_1().IsEnabled(false);
				slider_Fan_Speed_1().IsEnabled(false);
			}

			//Fan Temperature 1
			if (tuningFanSettings.FanTemp1.Support && tuningFanSettings.FanTemp1.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanTemp1.Minimum.has_value())
				{
					slider_Fan_Temp_1().Minimum(tuningFanSettings.FanTemp1.Minimum.value());
					slider_Fan_Temp_1().Maximum(tuningFanSettings.FanTemp1.Maximum.value());
					slider_Fan_Temp_1().StepFrequency(tuningFanSettings.FanTemp1.Step.value());
					slider_Fan_Temp_1().SmallChange(tuningFanSettings.FanTemp1.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanTemp1.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Temp_1().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_1_Temp_Value().Text(number_to_wstring(valueInt) + L"°C");

				//Enable or disable interface
				textbox_Fan_Temp_1().IsEnabled(true);
				slider_Fan_Temp_1().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Temp_1().IsEnabled(false);
				slider_Fan_Temp_1().IsEnabled(false);
			}

			//Fan Speed 2
			if (tuningFanSettings.FanSpeed2.Support && tuningFanSettings.FanSpeed2.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeed2.Minimum.has_value())
				{
					slider_Fan_Speed_2().Minimum(tuningFanSettings.FanSpeed2.Minimum.value());
					slider_Fan_Speed_2().Maximum(tuningFanSettings.FanSpeed2.Maximum.value());
					slider_Fan_Speed_2().StepFrequency(tuningFanSettings.FanSpeed2.Step.value());
					slider_Fan_Speed_2().SmallChange(tuningFanSettings.FanSpeed2.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeed2.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_2().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_2_Speed_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_2().IsEnabled(true);
				slider_Fan_Speed_2().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_2().IsEnabled(false);
				slider_Fan_Speed_2().IsEnabled(false);
			}

			//Fan Temperature 2
			if (tuningFanSettings.FanTemp2.Support && tuningFanSettings.FanTemp2.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanTemp2.Minimum.has_value())
				{
					slider_Fan_Temp_2().Minimum(tuningFanSettings.FanTemp2.Minimum.value());
					slider_Fan_Temp_2().Maximum(tuningFanSettings.FanTemp2.Maximum.value());
					slider_Fan_Temp_2().StepFrequency(tuningFanSettings.FanTemp2.Step.value());
					slider_Fan_Temp_2().SmallChange(tuningFanSettings.FanTemp2.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanTemp2.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Temp_2().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_2_Temp_Value().Text(number_to_wstring(valueInt) + L"°C");

				//Enable or disable interface
				textbox_Fan_Temp_2().IsEnabled(true);
				slider_Fan_Temp_2().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Temp_2().IsEnabled(false);
				slider_Fan_Temp_2().IsEnabled(false);
			}

			//Fan Speed 3
			if (tuningFanSettings.FanSpeed3.Support && tuningFanSettings.FanSpeed3.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeed3.Minimum.has_value())
				{
					slider_Fan_Speed_3().Minimum(tuningFanSettings.FanSpeed3.Minimum.value());
					slider_Fan_Speed_3().Maximum(tuningFanSettings.FanSpeed3.Maximum.value());
					slider_Fan_Speed_3().StepFrequency(tuningFanSettings.FanSpeed3.Step.value());
					slider_Fan_Speed_3().SmallChange(tuningFanSettings.FanSpeed3.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeed3.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_3().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_3_Speed_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_3().IsEnabled(true);
				slider_Fan_Speed_3().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_3().IsEnabled(false);
				slider_Fan_Speed_3().IsEnabled(false);
			}

			//Fan Temperature 3
			if (tuningFanSettings.FanTemp3.Support && tuningFanSettings.FanTemp3.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanTemp3.Minimum.has_value())
				{
					slider_Fan_Temp_3().Minimum(tuningFanSettings.FanTemp3.Minimum.value());
					slider_Fan_Temp_3().Maximum(tuningFanSettings.FanTemp3.Maximum.value());
					slider_Fan_Temp_3().StepFrequency(tuningFanSettings.FanTemp3.Step.value());
					slider_Fan_Temp_3().SmallChange(tuningFanSettings.FanTemp3.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanTemp3.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Temp_3().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_3_Temp_Value().Text(number_to_wstring(valueInt) + L"°C");

				//Enable or disable interface
				textbox_Fan_Temp_3().IsEnabled(true);
				slider_Fan_Temp_3().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Temp_3().IsEnabled(false);
				slider_Fan_Temp_3().IsEnabled(false);
			}

			//Fan Speed 4
			if (tuningFanSettings.FanSpeed4.Support && tuningFanSettings.FanSpeed4.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeed4.Minimum.has_value())
				{
					slider_Fan_Speed_4().Minimum(tuningFanSettings.FanSpeed4.Minimum.value());
					slider_Fan_Speed_4().Maximum(tuningFanSettings.FanSpeed4.Maximum.value());
					slider_Fan_Speed_4().StepFrequency(tuningFanSettings.FanSpeed4.Step.value());
					slider_Fan_Speed_4().SmallChange(tuningFanSettings.FanSpeed4.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeed4.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_4().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_4_Speed_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_4().IsEnabled(true);
				slider_Fan_Speed_4().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_4().IsEnabled(false);
				slider_Fan_Speed_4().IsEnabled(false);
			}

			//Fan Temperature 4
			if (tuningFanSettings.FanTemp4.Support && tuningFanSettings.FanTemp4.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanTemp4.Minimum.has_value())
				{
					slider_Fan_Temp_4().Minimum(tuningFanSettings.FanTemp4.Minimum.value());
					slider_Fan_Temp_4().Maximum(tuningFanSettings.FanTemp4.Maximum.value());
					slider_Fan_Temp_4().StepFrequency(tuningFanSettings.FanTemp4.Step.value());
					slider_Fan_Temp_4().SmallChange(tuningFanSettings.FanTemp4.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanTemp4.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Temp_4().Value(valueInt);

				//Set hint value
				textblock_Fan_Curve_4_Temp_Value().Text(number_to_wstring(valueInt) + L"°C");

				//Enable or disable interface
				textbox_Fan_Temp_4().IsEnabled(true);
				slider_Fan_Temp_4().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Temp_4().IsEnabled(false);
				slider_Fan_Temp_4().IsEnabled(false);
			}

			//Fan Speed Minimum
			if (tuningFanSettings.FanSpeedMin.Support && tuningFanSettings.FanSpeedMin.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeedMin.Minimum.has_value())
				{
					slider_Fan_Speed_Min().Minimum(tuningFanSettings.FanSpeedMin.Minimum.value());
					slider_Fan_Speed_Min().Maximum(tuningFanSettings.FanSpeedMin.Maximum.value());
					slider_Fan_Speed_Min().StepFrequency(tuningFanSettings.FanSpeedMin.Step.value());
					slider_Fan_Speed_Min().SmallChange(tuningFanSettings.FanSpeedMin.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeedMin.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_Min().Value(valueInt);

				//Set hint value
				textblock_Fan_Speed_Min_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_Min().IsEnabled(true);
				slider_Fan_Speed_Min().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_Min().IsEnabled(false);
				slider_Fan_Speed_Min().IsEnabled(false);
			}

			//Fan Speed Maximum
			if (tuningFanSettings.FanSpeedMax.Support && tuningFanSettings.FanSpeedMax.Get(settingType, true).has_value())
			{
				//Set interface
				if (tuningFanSettings.FanSpeedMax.Minimum.has_value())
				{
					slider_Fan_Speed_Max().Minimum(tuningFanSettings.FanSpeedMax.Minimum.value());
					slider_Fan_Speed_Max().Maximum(tuningFanSettings.FanSpeedMax.Maximum.value());
					slider_Fan_Speed_Max().StepFrequency(tuningFanSettings.FanSpeedMax.Step.value());
					slider_Fan_Speed_Max().SmallChange(tuningFanSettings.FanSpeedMax.Step.value());
				}

				//Get setting
				int valueInt = tuningFanSettings.FanSpeedMax.Get(settingType, true).value();

				//Set setting value
				slider_Fan_Speed_Max().Value(valueInt);

				//Set hint value
				textblock_Fan_Speed_Max_Value().Text(number_to_wstring(valueInt) + L"%");

				//Enable or disable interface
				textbox_Fan_Speed_Max().IsEnabled(true);
				slider_Fan_Speed_Max().IsEnabled(true);
			}
			else
			{
				//Enable or disable interface
				textbox_Fan_Speed_Max().IsEnabled(false);
				slider_Fan_Speed_Max().IsEnabled(false);
			}

			//Update fan graph
			UpdateFanGraphGpu(tuningFanSettings);

			//Update fan control mode interface
			UpdateFanControlModeInterface(tuningFanSettings);

			//Enable or disable tuning interface
			if (!tuningFanSettings.TuningSupport)
			{
				//Top buttons
				button_AppSelect_Tuning().IsEnabled(false);
				button_AppAdd_Tuning().IsEnabled(false);
				button_AppRemove_Tuning().IsEnabled(false);
				button_Tuning_Apply().IsEnabled(false);
				button_Tuning_Reset().IsEnabled(false);
				button_Tuning_Import().IsEnabled(false);
				button_Tuning_Export().IsEnabled(false);

				//Custom settings
				toggleswitch_KeepActive().IsEnabled(false);
				combobox_FanControlMode().IsEnabled(false);
			}
			else
			{
				//Top buttons
				button_AppSelect_Tuning().IsEnabled(true);
				button_AppAdd_Tuning().IsEnabled(true);
				button_AppRemove_Tuning().IsEnabled(true);
				button_Tuning_Apply().IsEnabled(true);
				button_Tuning_Reset().IsEnabled(true);
				button_Tuning_Import().IsEnabled(true);
				button_Tuning_Export().IsEnabled(true);

				//Custom settings
				toggleswitch_KeepActive().IsEnabled(true);
				combobox_FanControlMode().IsEnabled(true);
			}

			//Enable or disable fan interface
			if (!tuningFanSettings.FanSupport)
			{
				//Top buttons
				button_Fan_Apply().IsEnabled(false);
				button_Fan_Reset().IsEnabled(false);
				button_Fan_Import().IsEnabled(false);
				button_Fan_Export().IsEnabled(false);
			}
			else
			{
				//Top buttons
				button_Fan_Apply().IsEnabled(true);
				button_Fan_Reset().IsEnabled(true);
				button_Fan_Import().IsEnabled(true);
				button_Fan_Export().IsEnabled(true);
			}

			//Return result
			AVDebugWriteLine(L"Tuning and fans settings applied to interface (ADL)");
			return true;
		}
		catch (...)
		{
			//Return result
			AVDebugWriteLine(L"Failed applying tuning and fans settings to interface (ADL)");
			return false;
		}
	}
}