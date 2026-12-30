#pragma once
#include "pch.h"
#include "MainPage.h"
#include "MainVariables.h"

namespace winrt::RadeonTuner::implementation
{
	winrt::IAsyncAction MainPage::AdlxValuesLoadSelectDisplayApp(int dispAdapterIndex, int dispDisplayIndex, std::wstring application)
	{
		try
		{
			//Disable saving
			disable_saving = true;

			//Get current and default settings
			DisplaySettings displaySettingsAdl = DisplaySettings_Generate_FromADL(dispAdapterIndex, dispDisplayIndex, application, false).value();

			//Add settings profile
			if (DisplaySettings_Profile_Add(displaySettingsAdl))
			{
				//Save settings profile
				DisplaySettings_Profiles_SaveToFile();
			}

			//Device identifier
			std::wstring deviceId = displaySettingsAdl.DeviceId.value();

			//Get and set settings
			displaySettingsProfile = DisplaySettings_Profile_Get(deviceId, application).value();

			//Convert settings values to interface
			DisplaySettings_Convert_ToUI_Adl(displaySettingsAdl, AdlSettingGet::Current);
			DisplaySettings_Convert_ToUI_Profile(displaySettingsProfile, AdlSettingGet::Current);

			//Update button text
			textblock_AppSelect_Display().Text(application);

			//Disable or enable settings
			if (displaySettingsProfile.Global())
			{
				//Enable settings
				combobox_Display_Resolution().IsEnabled(true);
				combobox_Display_RefreshRate().IsEnabled(true);
				combobox_Display_Orientation().IsEnabled(true);

				//Eyefinity settings
				toggleswitch_Eyefinity_Automatic().IsEnabled(false);
				button_Eyefinity_Manage().IsEnabled(true);

				//Check if an application profile has Automatic Eyefinity enabled
				if (Adl_Eyefinity_Automatic_IsEnabled())
				{
					image_Eyefinity_Automatic_Profile_Used().Visibility(Visibility::Visible);
					button_Eyefinity_Enable().IsEnabled(false);
					button_Eyefinity_Disable().IsEnabled(false);
					button_Eyefinity_Overlay_Enable().IsEnabled(false);
					button_Eyefinity_Overlay_Disable().IsEnabled(false);
				}
				else
				{
					image_Eyefinity_Automatic_Profile_Used().Visibility(Visibility::Collapsed);
					button_Eyefinity_Enable().IsEnabled(true);
					button_Eyefinity_Disable().IsEnabled(true);
					button_Eyefinity_Overlay_Enable().IsEnabled(true);
					button_Eyefinity_Overlay_Disable().IsEnabled(true);
				}
			}
			else
			{
				//Disable settings
				combobox_Display_Resolution().IsEnabled(false);
				combobox_Display_RefreshRate().IsEnabled(false);
				combobox_Display_Orientation().IsEnabled(false);
				toggleswitch_Display_HdrEnabled().IsEnabled(false);
				combobox_Display_HdrProfileType().IsEnabled(false);
				toggleswitch_Display_VSR().IsEnabled(false);
				toggleswitch_Display_GpuScaling().IsEnabled(false);
				toggleswitch_Display_IntegerScaling().IsEnabled(false);
				combobox_Display_ScalingMode().IsEnabled(false);
				toggleswitch_Display_VariBright().IsEnabled(false);
				combobox_Display_VariBright_Level().IsEnabled(false);
				combobox_Display_ColorDepth().IsEnabled(false);
				combobox_Display_PixelFormat().IsEnabled(false);
				toggleswitch_Display_HDCPSupport().IsEnabled(false);

				//Eyefinity settings
				toggleswitch_Eyefinity_Automatic().IsEnabled(true);
				button_Eyefinity_Manage().IsEnabled(false);
				button_Eyefinity_Enable().IsEnabled(false);
				button_Eyefinity_Disable().IsEnabled(false);
				image_Eyefinity_Automatic_Profile_Used().Visibility(Visibility::Collapsed);
			}

			//Update button colors
			bool usingProfile = displaySettingsProfile.UsingProfile;
			bool globalProfile = displaySettingsProfile.Global();
			bool matchingProfile = DisplaySettings_Match(displaySettingsProfile, displaySettingsAdl, !globalProfile);
			if (usingProfile && !matchingProfile)
			{
				SolidColorBrush colorIgnored = Application::Current().Resources().Lookup(box_value(L"ApplicationIgnoredBrush")).as<SolidColorBrush>();
				button_Display_Apply().Background(colorIgnored);
			}
			else
			{
				SolidColorBrush colorValid = Application::Current().Resources().Lookup(box_value(L"ApplicationValidBrush")).as<SolidColorBrush>();
				button_Display_Apply().Background(colorValid);
			}

			//Update status icon
			if (usingProfile)
			{
				image_Display_Used().Visibility(Visibility::Visible);
			}
			else
			{
				image_Display_Used().Visibility(Visibility::Collapsed);
			}

			//Reload display resolution
			co_await DisplayList_Combined(false);

			//Enable saving
			co_await AsyncTaskDelay(100, AppVariables::App.GetDispatcher());
			disable_saving = false;

			//Set result
			AVDebugWriteLine(L"ADLX loaded display values: " << deviceId << L" / " << application);
		}
		catch (...)
		{
			//Set result
			AVDebugWriteLine("ADLX failed loading display values.");
		}
	}

	void MainPage::AdlxValuesLoadEyefinityDisplays()
	{
		try
		{
			//Get all displays
			std::vector<ADLDisplayInfo> displayList = AdlGetDisplayAll();
			int displayCount = displayList.size();

			//Create item collection
			auto itemCollectionEyefinity = winrt::single_threaded_observable_vector<RadeonTuner::DisplayDetailsIdl>();

			//Add all displays
			for (ADLDisplayInfo& displayInfo : displayList)
			{
				//Get adapter and display index
				int displayAdapterIndex = displayInfo.displayID.iDisplayLogicalAdapterIndex;
				int displayDisplayIndex = displayInfo.displayID.iDisplayLogicalIndex;

				//Get display name
				std::wstring displayNameString = char_to_wstring(displayInfo.strDisplayName) + L" (" + number_to_wstring(displayInfo.displayID.iDisplayLogicalAdapterIndex) + L"/" + number_to_wstring(displayInfo.displayID.iDisplayLogicalIndex) + L")";

				//Eyefinity displays list
				RadeonTuner::DisplayDetailsIdl displayDetails;
				displayDetails.IndexAdapter(displayAdapterIndex);
				displayDetails.IndexDisplay(displayDisplayIndex);
				displayDetails.Name(displayNameString);
				itemCollectionEyefinity.Append(displayDetails);

				//Set min and max rows and columns based on display count
				slider_Eyefinity_Rows().Minimum(1);
				slider_Eyefinity_Rows().Maximum(displayCount);
				slider_Eyefinity_Columns().Minimum(1);
				slider_Eyefinity_Columns().Maximum(displayCount);
			}

			//Set listview items source
			listview_EyefinityMonitorIndex().ItemsSource(itemCollectionEyefinity);

			//Set result
			AVDebugWriteLine("ADLX loaded eyefinity values.");
		}
		catch (...)
		{
			//Set result
			AVDebugWriteLine("ADLX failed loading eyefinity values.");
		}
	}
}