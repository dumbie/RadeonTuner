#pragma once
#include "pch.h"
#include "MainPage.h"
#include "MainVariables.h"

namespace winrt::RadeonTuner::implementation
{
	void MainPage::toggleswitch_Fan_Zero_Rpm_Toggled(IInspectable const& sender, RoutedEventArgs const& e)
	{
		try
		{
			//Check if saving is disabled
			if (disable_saving) { return; }

			//Get setting value
			auto newSender = sender.as<ToggleSwitch>();
			bool newValue = newSender.IsOn();

			if (newValue)
			{
				//Show or hide Zero RPM line
				grid_Fan_Zero_Rpm_Line_Profile().Visibility(Visibility::Visible);
				border_Fan_Zero_Rpm_Range().Visibility(Visibility::Visible);
			}
			else
			{
				//Show or hide Zero RPM line
				grid_Fan_Zero_Rpm_Line_Profile().Visibility(Visibility::Collapsed);
				border_Fan_Zero_Rpm_Range().Visibility(Visibility::Collapsed);
			}

			//Adjust button colors
			SolidColorBrush colorIgnored = Application::Current().Resources().Lookup(box_value(L"ApplicationIgnoredBrush")).as<SolidColorBrush>();
			button_Tuning_Apply().Background(colorIgnored);
			button_Fan_Apply().Background(colorIgnored);

			//Update current value
			tuningFanSettingsProfile.FanZeroRpm.Current = newValue;
		}
		catch (...) {}
	}

	void MainPage::combobox_FanControlMode_SelectionChanged(IInspectable const& sender, SelectionChangedEventArgs const& e)
	{
		try
		{
			//Check if saving is disabled
			if (disable_saving) { return; }

			//Get setting value
			int newValue = combobox_FanControlMode().SelectedIndex();

			//Adjust button colors
			SolidColorBrush colorIgnored = Application::Current().Resources().Lookup(box_value(L"ApplicationIgnoredBrush")).as<SolidColorBrush>();
			button_Tuning_Apply().Background(colorIgnored);
			button_Fan_Apply().Background(colorIgnored);

			//Update current value
			tuningFanSettingsProfile.FanControlMode.Current = newValue;

			//Update fan control mode interface
			UpdateFanControlModeInterface(tuningFanSettingsProfile);
		}
		catch (...) {}
	}

	void MainPage::combobox_FanRangedCurve_SelectionChanged(IInspectable const& sender, SelectionChangedEventArgs const& e)
	{
		try
		{
			//Check if saving is disabled
			if (disable_saving) { return; }

			//Get setting value
			int newValue = combobox_FanRangedCurve().SelectedIndex();

			//Adjust button colors
			SolidColorBrush colorIgnored = Application::Current().Resources().Lookup(box_value(L"ApplicationIgnoredBrush")).as<SolidColorBrush>();
			button_Tuning_Apply().Background(colorIgnored);
			button_Fan_Apply().Background(colorIgnored);

			//Update current value
			tuningFanSettingsProfile.FanRangedCurve.Current = newValue;
		}
		catch (...) {}
	}

	void MainPage::slider_FanRanged_ValueChanged(IInspectable const& sender, RangeBaseValueChangedEventArgs const& e)
	{
		try
		{
			//Check if saving is disabled
			if (disable_saving) { return; }

			//Get setting value
			int minValue = (int)slider_Fan_Speed_Min().Value();
			int maxValue = (int)slider_Fan_Speed_Max().Value();

			//Match values
			if (minValue > maxValue)
			{
				slider_Fan_Speed_Max().Value(minValue);
			}
			if (maxValue < minValue)
			{
				slider_Fan_Speed_Min().Value(maxValue);
			}

			//Adjust button colors
			SolidColorBrush colorIgnored = Application::Current().Resources().Lookup(box_value(L"ApplicationIgnoredBrush")).as<SolidColorBrush>();
			button_Tuning_Apply().Background(colorIgnored);
			button_Fan_Apply().Background(colorIgnored);

			//Update current value
			tuningFanSettingsProfile.FanSpeedMin.Current = minValue;
			tuningFanSettingsProfile.FanSpeedMax.Current = maxValue;
		}
		catch (...) {}
	}

	void MainPage::slider_FanCurve_ValueChanged(IInspectable const& sender, RangeBaseValueChangedEventArgs const& e)
	{
		try
		{
			//Check if saving is disabled
			if (disable_saving) { return; }

			//Fix when changing values with textbox fan curve is not adapted

			//Validate and update fan graph
			std::function<void()> invokeVoid = [&]
				{
					ValidateFanSettings();
					UpdateFanGraphProfile();
				};
			AppVariables::App.DispatcherInvoke(invokeVoid);

			//Adjust button colors
			SolidColorBrush colorIgnored = Application::Current().Resources().Lookup(box_value(L"ApplicationIgnoredBrush")).as<SolidColorBrush>();
			button_Tuning_Apply().Background(colorIgnored);
			button_Fan_Apply().Background(colorIgnored);

			//Update current value
			tuningFanSettingsProfile.FanSpeed0.Current = (int)slider_Fan_Speed_0().Value();
			tuningFanSettingsProfile.FanSpeed1.Current = (int)slider_Fan_Speed_1().Value();
			tuningFanSettingsProfile.FanSpeed2.Current = (int)slider_Fan_Speed_2().Value();
			tuningFanSettingsProfile.FanSpeed3.Current = (int)slider_Fan_Speed_3().Value();
			tuningFanSettingsProfile.FanSpeed4.Current = (int)slider_Fan_Speed_4().Value();
			tuningFanSettingsProfile.FanTemp0.Current = (int)slider_Fan_Temp_0().Value();
			tuningFanSettingsProfile.FanTemp1.Current = (int)slider_Fan_Temp_1().Value();
			tuningFanSettingsProfile.FanTemp2.Current = (int)slider_Fan_Temp_2().Value();
			tuningFanSettingsProfile.FanTemp3.Current = (int)slider_Fan_Temp_3().Value();
			tuningFanSettingsProfile.FanTemp4.Current = (int)slider_Fan_Temp_4().Value();
		}
		catch (...) {}
	}

	void MainPage::ValidateFanSettings()
	{
		try
		{
			//Fix cleanup and improve method

			//Validate fan speed
			float fanSpeed0 = slider_Fan_Speed_0().Value();
			float fanSpeed1 = slider_Fan_Speed_1().Value();
			float fanSpeed2 = slider_Fan_Speed_2().Value();
			float fanSpeed3 = slider_Fan_Speed_3().Value();
			float fanSpeed4 = slider_Fan_Speed_4().Value();

			if (fanSpeed4 < fanSpeed3)
			{
				slider_Fan_Speed_4().Value(fanSpeed3);
			}
			if (fanSpeed3 < fanSpeed2)
			{
				slider_Fan_Speed_3().Value(fanSpeed2);
			}
			if (fanSpeed3 > fanSpeed4)
			{
				slider_Fan_Speed_3().Value(fanSpeed4);
			}
			if (fanSpeed2 < fanSpeed1)
			{
				slider_Fan_Speed_2().Value(fanSpeed1);
			}
			if (fanSpeed2 > fanSpeed3)
			{
				slider_Fan_Speed_2().Value(fanSpeed3);
			}
			if (fanSpeed1 < fanSpeed0)
			{
				slider_Fan_Speed_1().Value(fanSpeed0);
			}
			if (fanSpeed1 > fanSpeed2)
			{
				slider_Fan_Speed_1().Value(fanSpeed2);
			}
			if (fanSpeed0 > fanSpeed1)
			{
				slider_Fan_Speed_0().Value(fanSpeed1);
			}

			//Validate fan temperature
			float fanTempOffset = 5;
			float fanTemp0 = slider_Fan_Temp_0().Value();
			float fanTemp1 = slider_Fan_Temp_1().Value();
			float fanTemp2 = slider_Fan_Temp_2().Value();
			float fanTemp3 = slider_Fan_Temp_3().Value();
			float fanTemp4 = slider_Fan_Temp_4().Value();

			float fanTempMax0 = fanTemp1 - fanTempOffset;
			float fanTempMin1 = fanTemp0 + fanTempOffset;
			float fanTempMax1 = fanTemp2 - fanTempOffset;
			float fanTempMin2 = fanTemp1 + fanTempOffset;
			float fanTempMax2 = fanTemp3 - fanTempOffset;
			float fanTempMin3 = fanTemp2 + fanTempOffset;
			float fanTempMax3 = fanTemp4 - fanTempOffset;
			float fanTempMin4 = fanTemp3 + fanTempOffset;

			if (fanTemp4 < fanTempMin4)
			{
				slider_Fan_Temp_4().Value(fanTempMin4);
			}
			if (fanTemp3 < fanTempMin3)
			{
				slider_Fan_Temp_3().Value(fanTempMin3);
			}
			if (fanTemp3 > fanTempMax3)
			{
				slider_Fan_Temp_3().Value(fanTempMax3);
			}
			if (fanTemp2 < fanTempMin2)
			{
				slider_Fan_Temp_2().Value(fanTempMin2);
			}
			if (fanTemp2 > fanTempMax2)
			{
				slider_Fan_Temp_2().Value(fanTempMax2);
			}
			if (fanTemp1 < fanTempMin1)
			{
				slider_Fan_Temp_1().Value(fanTempMin1);
			}
			if (fanTemp1 > fanTempMax1)
			{
				slider_Fan_Temp_1().Value(fanTempMax1);
			}
			if (fanTemp0 > fanTempMax0)
			{
				slider_Fan_Temp_0().Value(fanTempMax0);
			}

			//Set result
			//AVDebugWriteLine("ADLX validated fan settings.");
		}
		catch (...) {}
	}

	void MainPage::UpdateFanControlModeInterface(TuningFanSettings tuningFanSettings)
	{
		try
		{
			//Get setting
			FanControlModes valueObject = (FanControlModes)tuningFanSettings.FanControlMode.Current.value();

			//Check used fan control mode
			if (valueObject == FanControlModes::NoFanControl)
			{
				stackpanel_FanControl_RangedFanSpeed().Visibility(Visibility::Collapsed);
				stackpanel_FanControl_Curve().Visibility(Visibility::Collapsed);
				stackpanel_FanControl_FanZeroRpm().Visibility(Visibility::Collapsed);
			}
			else if (valueObject == FanControlModes::FanZeroRpmOnly)
			{
				stackpanel_FanControl_RangedFanSpeed().Visibility(Visibility::Collapsed);
				stackpanel_FanControl_Curve().Visibility(Visibility::Collapsed);
				stackpanel_FanControl_FanZeroRpm().Visibility(Visibility::Visible);
			}
			else if (valueObject == FanControlModes::RangedFanSpeed)
			{
				stackpanel_FanControl_RangedFanSpeed().Visibility(Visibility::Visible);
				stackpanel_FanControl_Curve().Visibility(Visibility::Collapsed);
				stackpanel_FanControl_FanZeroRpm().Visibility(Visibility::Visible);
			}
			else if (valueObject == FanControlModes::CustomFanCurve)
			{
				stackpanel_FanControl_RangedFanSpeed().Visibility(Visibility::Collapsed);
				stackpanel_FanControl_Curve().Visibility(Visibility::Visible);
				stackpanel_FanControl_FanZeroRpm().Visibility(Visibility::Visible);
			}
		}
		catch (...) {}
	}

	void MainPage::UpdateFanGraphGpu(TuningFanSettings tuningFanSettings)
	{
		try
		{
			//Speed vertical Y
			//Temperature horizontal X
			PointCollection fanPoints;

			//Get minimum and maximum
			int fanSpeedMinimum = tuningFanSettings.FanSpeed0.Minimum.value();
			int fanSpeedMaximum = tuningFanSettings.FanSpeed0.Maximum.value();

			//Get graph size
			int graphWidth = 500;
			int graphHeight = 100;

			//Add fan points
			float fanSpeedStart = fanSpeedMaximum - tuningFanSettings.FanSpeed0.Current.value();
			float fanTempStart = 0;
			fanPoints.Append(Point{ fanTempStart, fanSpeedStart });

			float fanSpeed0 = fanSpeedMaximum - tuningFanSettings.FanSpeed0.Current.value();
			float fanTemp0 = (double)tuningFanSettings.FanTemp0.Current.value() / 100 * graphWidth;
			fanPoints.Append(Point{ fanTemp0, fanSpeed0 });

			float fanSpeed1 = fanSpeedMaximum - tuningFanSettings.FanSpeed1.Current.value();
			float fanTemp1 = (double)tuningFanSettings.FanTemp1.Current.value() / 100 * graphWidth;
			fanPoints.Append(Point{ fanTemp1, fanSpeed1 });

			float fanSpeed2 = fanSpeedMaximum - tuningFanSettings.FanSpeed2.Current.value();
			float fanTemp2 = (double)tuningFanSettings.FanTemp2.Current.value() / 100 * graphWidth;
			fanPoints.Append(Point{ fanTemp2, fanSpeed2 });

			float fanSpeed3 = fanSpeedMaximum - tuningFanSettings.FanSpeed3.Current.value();
			float fanTemp3 = (double)tuningFanSettings.FanTemp3.Current.value() / 100 * graphWidth;
			fanPoints.Append(Point{ fanTemp3, fanSpeed3 });

			float fanSpeed4 = fanSpeedMaximum - tuningFanSettings.FanSpeed4.Current.value();
			float fanTemp4 = (double)tuningFanSettings.FanTemp4.Current.value() / 100 * graphWidth;
			fanPoints.Append(Point{ fanTemp4, fanSpeed4 });

			float fanSpeedEnd = fanSpeedMaximum - tuningFanSettings.FanSpeed4.Current.value();
			float fanTempEnd = graphWidth;
			fanPoints.Append(Point{ fanTempEnd, fanSpeedEnd });

			//Set zero rpm line position
			if (tuningFanSettings.FanZeroTemp >= 0)
			{
				float fanZeroLinePosition = (double)tuningFanSettings.FanZeroTemp / 100 * graphWidth;
				grid_Fan_Zero_Rpm_Line_Gpu().Margin(Thickness(fanZeroLinePosition, 0, 0, 0));
				grid_Fan_Zero_Rpm_Line_Profile().Margin(Thickness(fanZeroLinePosition, 0, 0, 0));
				border_Fan_Zero_Rpm_Range().Width(fanZeroLinePosition + 6);
			}

			//Set fan points to polyline
			polyline_Fan_Lines_Gpu().Points(fanPoints);

			//Set result
			//AVDebugWriteLine("Updated gpu fan graph.");
		}
		catch (...) {}
	}

	void MainPage::UpdateFanGraphProfile()
	{
		try
		{
			//Speed vertical Y
			//Temperature horizontal X
			PointCollection fanPoints;

			//Get minimum and maximum
			int fanSpeedMinimum = slider_Fan_Speed_0().Minimum();
			int fanSpeedMaximum = slider_Fan_Speed_0().Maximum();

			//Get graph size
			int graphWidth = 500;
			int graphHeight = 100;

			//Add fan points
			float fanSpeedStart = fanSpeedMaximum - slider_Fan_Speed_0().Value();
			float fanTempStart = 0;
			fanPoints.Append(Point{ fanTempStart, fanSpeedStart });

			float fanSpeed0 = fanSpeedMaximum - slider_Fan_Speed_0().Value();
			float fanTemp0 = slider_Fan_Temp_0().Value() / 100 * graphWidth;
			ellipse_Fan_Point_0().Margin(Thickness(fanTemp0 + 1, fanSpeed0 + 1, 0, 0));
			fanPoints.Append(Point{ fanTemp0, fanSpeed0 });

			float fanSpeed1 = fanSpeedMaximum - slider_Fan_Speed_1().Value();
			float fanTemp1 = slider_Fan_Temp_1().Value() / 100 * graphWidth;
			ellipse_Fan_Point_1().Margin(Thickness(fanTemp1 + 1, fanSpeed1 + 1, 0, 0));
			fanPoints.Append(Point{ fanTemp1, fanSpeed1 });

			float fanSpeed2 = fanSpeedMaximum - slider_Fan_Speed_2().Value();
			float fanTemp2 = slider_Fan_Temp_2().Value() / 100 * graphWidth;
			ellipse_Fan_Point_2().Margin(Thickness(fanTemp2 + 1, fanSpeed2 + 1, 0, 0));
			fanPoints.Append(Point{ fanTemp2, fanSpeed2 });

			float fanSpeed3 = fanSpeedMaximum - slider_Fan_Speed_3().Value();
			float fanTemp3 = slider_Fan_Temp_3().Value() / 100 * graphWidth;
			ellipse_Fan_Point_3().Margin(Thickness(fanTemp3 + 1, fanSpeed3 + 1, 0, 0));
			fanPoints.Append(Point{ fanTemp3, fanSpeed3 });

			float fanSpeed4 = fanSpeedMaximum - slider_Fan_Speed_4().Value();
			float fanTemp4 = slider_Fan_Temp_4().Value() / 100 * graphWidth;
			ellipse_Fan_Point_4().Margin(Thickness(fanTemp4 + 1, fanSpeed4 + 1, 0, 0));
			fanPoints.Append(Point{ fanTemp4, fanSpeed4 });

			float fanSpeedEnd = fanSpeedMaximum - slider_Fan_Speed_4().Value();
			float fanTempEnd = graphWidth;
			fanPoints.Append(Point{ fanTempEnd, fanSpeedEnd });

			//Update tooltips
			std::wstring fanTemp0String = float_to_wstring(slider_Fan_Temp_0().Value(), 0);
			std::wstring fanSpeed0String = float_to_wstring(slider_Fan_Speed_0().Value(), 0);
			wstring_to_tooltip(ellipse_Fan_Point_0(), L"Fan Curve 1 (" + fanSpeed0String + L"% " + fanTemp0String + L"°C)");

			std::wstring fanTemp1String = float_to_wstring(slider_Fan_Temp_1().Value(), 0);
			std::wstring fanSpeed1String = float_to_wstring(slider_Fan_Speed_1().Value(), 0);
			wstring_to_tooltip(ellipse_Fan_Point_1(), L"Fan Curve 2 (" + fanSpeed1String + L"% " + fanTemp1String + L"°C)");

			std::wstring fanTemp2String = float_to_wstring(slider_Fan_Temp_2().Value(), 0);
			std::wstring fanSpeed2String = float_to_wstring(slider_Fan_Speed_2().Value(), 0);
			wstring_to_tooltip(ellipse_Fan_Point_2(), L"Fan Curve 3 (" + fanSpeed2String + L"% " + fanTemp2String + L"°C)");

			std::wstring fanTemp3String = float_to_wstring(slider_Fan_Temp_3().Value(), 0);
			std::wstring fanSpeed3String = float_to_wstring(slider_Fan_Speed_3().Value(), 0);
			wstring_to_tooltip(ellipse_Fan_Point_3(), L"Fan Curve 4 (" + fanSpeed3String + L"% " + fanTemp3String + L"°C)");

			std::wstring fanTemp4String = float_to_wstring(slider_Fan_Temp_4().Value(), 0);
			std::wstring fanSpeed4String = float_to_wstring(slider_Fan_Speed_4().Value(), 0);
			wstring_to_tooltip(ellipse_Fan_Point_4(), L"Fan Curve 5 (" + fanSpeed4String + L"% " + fanTemp4String + L"°C)");

			//Set fan points to polyline
			polyline_Fan_Lines_Profile().Points(fanPoints);

			//Set result
			//AVDebugWriteLine("Updated profile fan graph.");
		}
		catch (...) {}
	}
}