#pragma once
#include "pch.h"

//Launchers
#include "SteamFuncLibraryFolders.h"
#include "SteamFuncAppInfo.h"
#include "SteamStructures.h"
#include "SteamFunctions.h"

#include "AppVariables.h"

#include "AdlAppsFunc.h"
#include "AdlAppsUnlock.h"
#include "AdlAppsSync.h"
#include "AdlAppsSetDefaults.h"
#include "AdlAppsAdd.h"
#include "AdlAppsLoad.h"
#include "AdlAppsRemove.h"
#include "AdlAppsProperty.h"

#include "AdlGraphicsStatus.h"
#include "AdlOverdrive8.h"
#include "AdlCustomResolution.h"
#include "AdlEyefinity.h"
#include "AdlRegistry.h"
#include "AdlGetDevices.h"
#include "AdlGetIdentifier.h"
#include "AdlInitialize.h"
#include "AdlCheck.h"
#include "AdlFunctions.h"

#include "AdlxInfoLoad.h"
#include "AdlxValuesPrepare.h"
#include "AdlxValuesExportDisplay.h"
#include "AdlxValuesImportDisplay.h"
#include "AdlxValuesExportGraphics.h"
#include "AdlxValuesImportGraphics.h"
#include "AdlxValuesExportTuning.h"
#include "AdlxValuesImportTuning.h"

#include "AdlxValuesLoadDevice.h"
#include "AdlxValuesLoadDisplay.h"
#include "AdlxValuesLoadGraphics.h"
#include "AdlxValuesLoadMultimedia.h"
#include "AdlxValuesLoadTuning.h"

#include "AdlxEventsDisplay.h"
#include "AdlxEventsFans.h"
#include "AdlxEventsGraphics.h"
#include "AdlxEventsMultimedia.h"
#include "AdlxEventsTuning.h"
#include "AdlxEventsSelect.h"

#include "MultimediaSettingsGenerateAdl.h"
#include "MultimediaSettingsConvertUIAdl.h"
#include "MultimediaSettingsConvertUIProfile.h"
#include "MultimediaSettingsApply.h"
#include "MultimediaSettingsProfile.h"
#include "MultimediaSettingsMatch.h"

#include "GraphicsFsrOverrideDll.h"
#include "GraphicsSettingsEnvironment.h"
#include "GraphicsSettingsGenerateAdlApp.h"
#include "GraphicsSettingsGenerateAdlRegistry.h"
#include "GraphicsSettingsConvertUIAdl.h"
#include "GraphicsSettingsConvertUIProfile.h"
#include "GraphicsSettingsProfile.h"
#include "GraphicsSettingsSupport.h"
#include "GraphicsSettingsMatch.h"
#include "GraphicsSettingsApply.h"
#include "AdlxResetShaderCache.h"

#include "DisplaySettingsGenerateAdl.h"
#include "DisplaySettingsConvertUIAdl.h"
#include "DisplaySettingsConvertUIProfile.h"
#include "DisplaySettingsResolution.h"
#include "DisplaySettingsDetails.h"
#include "DisplaySettingsGamma.h"
#include "DisplaySettingsMatch.h"
#include "DisplaySettingsApply.h"
#include "DisplaySettingsProfile.h"
#include "AdlEyefinityEvents.h"
#include "AdlCustomResolutionEvents.h"

#include "TuningFanSettingsGenerateAdl.h"
#include "TuningFanSettingsConvertUIAdl.h"
#include "TuningFanSettingsConvertUIProfile.h"
#include "TuningFanSettingsMatch.h"
#include "TuningFanSettingsApply.h"
#include "TuningFanSettingsProfile.h"
#include "AdlTuningMetrics.h"

#include "SettingFunc.h"
#include "SettingAdmin.h"
#include "SettingSave.h"
#include "SettingLoad.h"
#include "SettingValidate.h"
#include "SettingEnumerators.h"

#include "AppPickerInterface.h"
#include "AppPickerEvent.h"

#include "AdlxLoopDisplay.h"
#include "AdlxLoopDisplayEyefinity.h"
#include "AdlxLoopDisplayGamma.h"
#include "AdlxLoopDisplayProfile.h"
#include "AdlxLoopTuning.h"
#include "AdlxLoopTuningProfile.h"
#include "AdlxLoopProfile.h"
#include "AdlxLoopMetrics.h"
#include "AdlxLoopAccess.h"

#include "AdjustCursor.h"
#include "MessageBox.h"

#include "MainPage.h"
#if __has_include("MainPage.g.cpp")
#include "MainPage.g.cpp"
#endif

namespace winrt::RadeonTuner::implementation
{
	winrt::IAsyncAction MainPage::page_Loaded(IInspectable const& sender, RoutedEventArgs const& e)
	{
		try
		{
			//Fix check if DCH / UWP or downgraded driver is installed and warn not supported
			//Fix check if other overclock applications are running and warn user

			//Adjust theme style
			ThemeAdjustStyle();

			//Check driver software type
			if (AdlCheckDriverOnlySoftware())
			{
				grid_Main().IsHitTestVisible(false);
				std::vector<std::wstring> messageAnswers{ L"Continue anyways", L"Exit application" };
				int messageResult = co_await ShowMessageBox(L"Incompatible driver software type", L"It is highly recommended that you install your drivers using the 'Driver Only' software type and make sure the Adrenalin software is not installed to prevent possible issues with RadeonTuner.\n\nPlease reinstall your drivers using the 'Driver Only' software type and 'Factory Reset' option, you can find those options by clicking on 'Additional Options' in the Radeon driver setup.", messageAnswers);
				if (messageResult == 0)
				{
					//Enable interface
					grid_Main().IsHitTestVisible(true);
				}
				else
				{
					//Exit application
					AppVariables::App.Exit(true);
					co_return;
				}
			}

			//Initialize adl api
			std::wstring initResult_Adl = AdlInitialize();
			if (!initResult_Adl.empty())
			{
				grid_Main().IsHitTestVisible(false);
				std::vector<std::wstring> messageAnswers{ L"Run AMD Cleanup Utility", L"Exit application" };
				int messageResult = co_await ShowMessageBox(L"Failed initializing ADL", L"Please (re)install or update your AMD drivers, if this message keeps appearing try using the AMD Cleanup Utility and reinstall the drivers. (" + initResult_Adl + L")", messageAnswers);
				if (messageResult == 0)
				{
					//Launch driver cleanup utility
					LaunchDriverCleanup();

					//Exit application
					AppVariables::App.Exit(true);
					co_return;
				}
				else
				{
					//Exit application
					AppVariables::App.Exit(true);
					co_return;
				}
			}

			//Prepare adlx values
			AdlxValuesPrepare();

			//Load application profiles
			TuningFanSettings_Profiles_LoadFromFile();
			GraphicsSettings_Profiles_LoadFromFile();
			DisplaySettings_Profiles_LoadFromFile();
			MultimediaSettings_Profiles_LoadFromFile();

			//Get all available GPU's
			std::vector<AdapterInfo> listGpus = AdlGetGpuAll(false);
			if (listGpus.size() == 0)
			{
				grid_Main().IsHitTestVisible(false);
				std::vector<std::wstring> messageAnswers{ L"Run AMD Cleanup Utility", L"Exit application" };
				int messageResult = co_await ShowMessageBox(L"Failed to find any GPU's", L"Please (re)install or update your AMD drivers, if this message keeps appearing try using the AMD Cleanup Utility and reinstall the drivers.", messageAnswers);
				if (messageResult == 0)
				{
					//Launch driver cleanup utility
					LaunchDriverCleanup();

					//Exit application
					AppVariables::App.Exit(true);
					co_return;
				}
				else
				{
					//Exit application
					AppVariables::App.Exit(true);
					co_return;
				}
			}
			else
			{
				//Select defaults
				co_await AdlxValuesLoadSelectGpu(listGpus[0]);
			}

			//Get all displays
			//Note: No longer blocking launch when no displays are found, allowing workstations without a display.
			std::vector<ADLDisplayInfo> displayList = AdlGetDisplayAll();
			if (displayList.size() > 0)
			{
				//Select defaults
				co_await AdlxValuesLoadSelectDisplay(displayList[0]);
			}

			//Sync graphics profile settings
			AdlAppSyncAll();

			//Set default registry values
			AdlSetDefaultSettings();

			//Check admin setttings
			SettingAdmin();

			//Load settings
			co_await SettingLoad();

			//Show or hide experimental settings
			ShowExperimentalSettings(true);

			//Select default indexes
			SelectDefaultIndexes();

			//Start adlx loop metrics
			std::thread threadLoopMetrics(&MainPage::AdlxLoopMetrics, this);
			threadLoopMetrics.detach();

			//Start adlx loop keep active
			std::thread threadLoopKeepActive(&MainPage::AdlxLoopProfile, this);
			threadLoopKeepActive.detach();

			//Register application events
			vUISettings.ColorValuesChanged({ this, &MainPage::ThemeColorValuesChanged });

			//Check for application update
			std::optional<bool> setStartCheckUpdate = AppVariables::Settings.Load<bool>("StartCheckUpdate");
			if (setStartCheckUpdate.has_value() && setStartCheckUpdate.value())
			{
				UpdateCheckResult updateCheckResult = UpdateCheck(AppVariables::hInstance, "dumbie", "RadeonTuner");
				if (updateCheckResult.UpdateFound)
				{
					//Set update version
					vUpdateVersion = updateCheckResult.UpdateVersion;

					//Show update button
					button_Update_Launch().Visibility(Visibility::Visible);

					//Show notification
					AVDebugWriteLine(L"New application update found");
					ShowNotification(L"New application update found");
				}
			}

			//Update first launch setting
			AppVariables::Settings.Set("FirstLaunch", false);

			AVDebugWriteLine(L"Main page loaded.");
		}
		catch (...)
		{
			AVDebugWriteLine(L"Failed loading main page.");
		}
	}

	void MainPage::SelectDefaultIndexes()
	{
		try
		{
			//Select Eyefinity orientation
			combobox_EyefinityMonitorOrientation().SelectedIndex(0);

			//Select previous menu index
			int mainSelectIndex = 0;
			std::optional<int> prevMenuIndex = AppVariables::Settings.Load<int>("MenuIndex");
			if (prevMenuIndex.has_value())
			{
				mainSelectIndex = prevMenuIndex.value();
				//Check if selected index is exit button
				int exitButtonIndex = listview_Main().Items().Size() - 1;
				if (mainSelectIndex >= exitButtonIndex) { mainSelectIndex = 0; }
			}
			try
			{
				listview_Main().SelectedIndex(mainSelectIndex);
			}
			catch (...)
			{
				listview_Main().SelectedIndex(0);
			}
		}
		catch (...) {}
	}

	void MainPage::ShowExperimentalSettings(BOOL silent)
	{
		try
		{
			std::optional<bool> ShowExperimental = AppVariables::Settings.Load<bool>("ShowExperimental");
			if (ShowExperimental.has_value())
			{
				if (ShowExperimental.value())
				{
					//Enable or disable graphics settings
					stackpanel_FsrMultiFrameGenerationRatio().Visibility(Visibility::Visible);
					stackpanel_FsrOverrideMultiFrameGeneration().Visibility(Visibility::Visible);
					stackpanel_FsrOverrideRayRegeneration().Visibility(Visibility::Visible);
					stackpanel_FsrOverrideNeuralRadianceCaching().Visibility(Visibility::Visible);
					stackpanel_FluidMotion_Options().Visibility(Visibility::Visible);
					stackpanel_RadeonBoost_Options().Visibility(Visibility::Visible);
					stackpanel_FsrShowInformation().Visibility(Visibility::Visible);
					stackpanel_FsrDisableMLSwapchain().Visibility(Visibility::Visible);

					textblock_FsrDllLoadPath().Visibility(Visibility::Collapsed);
					textblock_FsrDllLoadPathExperimental().Visibility(Visibility::Visible);

					//Show notification
					if (!silent)
					{
						ShowNotification(L"Showing experimental settings");
						AVDebugWriteLine(L"Showing experimental settings");
					}
				}
				else
				{
					//Enable or disable graphics settings
					stackpanel_FsrMultiFrameGenerationRatio().Visibility(Visibility::Collapsed);
					stackpanel_FsrOverrideMultiFrameGeneration().Visibility(Visibility::Collapsed);
					stackpanel_FsrOverrideRayRegeneration().Visibility(Visibility::Collapsed);
					stackpanel_FsrOverrideNeuralRadianceCaching().Visibility(Visibility::Collapsed);
					stackpanel_FluidMotion_Options().Visibility(Visibility::Collapsed);
					stackpanel_RadeonBoost_Options().Visibility(Visibility::Collapsed);
					stackpanel_FsrShowInformation().Visibility(Visibility::Collapsed);
					stackpanel_FsrDisableMLSwapchain().Visibility(Visibility::Collapsed);

					textblock_FsrDllLoadPath().Visibility(Visibility::Visible);
					textblock_FsrDllLoadPathExperimental().Visibility(Visibility::Collapsed);

					//Show notification
					if (!silent)
					{
						ShowNotification(L"Hiding experimental settings");
						AVDebugWriteLine(L"Hiding experimental settings");
					}
				}
			}
		}
		catch (...) {}
	}

	void MainPage::listview_Main_SelectionChanged(IInspectable const& sender, SelectionChangedEventArgs const& e)
	{
		try
		{
			//Get selected index
			int selectedIndex = sender.as<ListView>().SelectedIndex();

			//Exit application
			if (selectedIndex == 7)
			{
				//Exit application
				AppVariables::App.Exit(true);
				return;
			}

			//Save selected index
			AppVariables::Settings.Set("MenuIndex", selectedIndex);

			//Hide all buttons
			stackpanel_Tuning_Buttons().Visibility(Visibility::Collapsed);
			stackpanel_Fan_Buttons().Visibility(Visibility::Collapsed);
			stackpanel_Graphics_Buttons().Visibility(Visibility::Collapsed);
			stackpanel_Display_Buttons().Visibility(Visibility::Collapsed);
			stackpanel_Multimedia_Buttons().Visibility(Visibility::Collapsed);
			stackpanel_Information_Buttons().Visibility(Visibility::Collapsed);

			//Hide all pages
			stackpanel_Graphics().Visibility(Visibility::Collapsed);
			stackpanel_Tuning().Visibility(Visibility::Collapsed);
			stackpanel_Fans().Visibility(Visibility::Collapsed);
			stackpanel_Display().Visibility(Visibility::Collapsed);
			stackpanel_Multimedia().Visibility(Visibility::Collapsed);
			stackpanel_Settings().Visibility(Visibility::Collapsed);
			stackpanel_Information().Visibility(Visibility::Collapsed);

			//Hide selection boxes
			button_GpuSelect().Visibility(Visibility::Collapsed);
			button_DisplaySelect().Visibility(Visibility::Collapsed);
			stackpanel_AppSelect_Graphics().Visibility(Visibility::Collapsed);
			stackpanel_AppSelect_Tuning().Visibility(Visibility::Collapsed);
			stackpanel_AppSelect_Display().Visibility(Visibility::Collapsed);
			stackpanel_AppSelect_Multimedia().Visibility(Visibility::Collapsed);

			//Hide GPU status bar
			border_Gpu_Status().Visibility(Visibility::Collapsed);

			//Make selected page visible
			if (selectedIndex == 0)
			{
				button_GpuSelect().Visibility(Visibility::Visible);
				stackpanel_AppSelect_Tuning().Visibility(Visibility::Visible);
				stackpanel_Tuning().Visibility(Visibility::Visible);
				stackpanel_Tuning_Buttons().Visibility(Visibility::Visible);

				//Show GPU status bar
				border_Gpu_Status().Visibility(Visibility::Visible);
			}
			else if (selectedIndex == 1)
			{
				button_GpuSelect().Visibility(Visibility::Visible);
				stackpanel_AppSelect_Tuning().Visibility(Visibility::Visible);
				stackpanel_Fans().Visibility(Visibility::Visible);
				stackpanel_Fan_Buttons().Visibility(Visibility::Visible);

				//Show GPU status bar
				border_Gpu_Status().Visibility(Visibility::Visible);
			}
			else if (selectedIndex == 2)
			{
				button_GpuSelect().Visibility(Visibility::Visible);
				stackpanel_AppSelect_Graphics().Visibility(Visibility::Visible);
				stackpanel_Graphics().Visibility(Visibility::Visible);
				stackpanel_Graphics_Buttons().Visibility(Visibility::Visible);

				//Show GPU status bar
				border_Gpu_Status().Visibility(Visibility::Visible);
			}
			else if (selectedIndex == 3)
			{
				button_DisplaySelect().Visibility(Visibility::Visible);
				stackpanel_AppSelect_Display().Visibility(Visibility::Visible);
				stackpanel_Display().Visibility(Visibility::Visible);
				stackpanel_Display_Buttons().Visibility(Visibility::Visible);
			}
			else if (selectedIndex == 4)
			{
				button_GpuSelect().Visibility(Visibility::Visible);
				stackpanel_AppSelect_Multimedia().Visibility(Visibility::Visible);
				stackpanel_Multimedia().Visibility(Visibility::Visible);
				stackpanel_Multimedia_Buttons().Visibility(Visibility::Visible);
			}
			else if (selectedIndex == 5)
			{
				stackpanel_Settings().Visibility(Visibility::Visible);
			}
			else if (selectedIndex == 6)
			{
				button_GpuSelect().Visibility(Visibility::Visible);
				stackpanel_Information().Visibility(Visibility::Visible);
				stackpanel_Information_Buttons().Visibility(Visibility::Visible);

				//Show GPU status bar
				border_Gpu_Status().Visibility(Visibility::Visible);
			}
		}
		catch (...) {}
	}

	void MainPage::ShowNotification(std::wstring text)
	{
		try
		{
			//Set notification text
			grid_Overlay_Notification().Visibility(Visibility::Visible);
			textblock_Notification_Text().Text(text);

			//Notification timer tick
			std::function<void(IInspectable const& sender, IInspectable const& e)> tickFunction = [&](auto, auto)
				{
					try
					{
						//Hide notification text
						grid_Overlay_Notification().Visibility(Visibility::Collapsed);

						//Stop notification timer
						TimerNotification.Stop();
					}
					catch (...) {}
				};

			//Start notification timer
			if (TimerNotification == NULL)
			{
				TimerNotification = winrt::Windows::UI::Xaml::DispatcherTimer();
				TimerNotification.Interval(TimeSpan(40000000));
				TimerNotification.Tick(tickFunction);
			}
			TimerNotification.Start();
		}
		catch (...) {}
	}

	void MainPage::ThemeColorValuesChanged(UISettings const& sender, IInspectable const& e)
	{
		try
		{
			std::function<void()> invokeVoid = [&]
				{
					//Adjust theme style
					ThemeAdjustStyle();
				};
			AppVariables::App.DispatcherInvoke(invokeVoid);
		}
		catch (...) {}
	}

	RADT_THEME_STYLE_ENUM MainPage::ThemeGetStyle()
	{
		RADT_THEME_STYLE_ENUM themeStyle = RADT_THEME_STYLE_ENUM::Gray;
		try
		{
			//Get setting theme style
			std::optional<int> setThemeStyle = AppVariables::Settings.Load<int>("ThemeStyle");
			if (setThemeStyle.has_value())
			{
				themeStyle = (RADT_THEME_STYLE_ENUM)setThemeStyle.value();
			}

			//Get system theme style
			if (themeStyle == RADT_THEME_STYLE_ENUM::System)
			{
				Windows::UI::Color systemColor = vUISettings.GetColorValue(UIColorType::Background);
				bool isColorLight = ((5 * systemColor.G) + (2 * systemColor.R) + systemColor.B) > (8 * 128);
				if (isColorLight)
				{
					//White theme
					themeStyle = RADT_THEME_STYLE_ENUM::White;
				}
				else
				{
					//Gray theme
					themeStyle = RADT_THEME_STYLE_ENUM::Gray;
				}
			}
		}
		catch (...) {}
		return themeStyle;
	}

	std::wstring MainPage::ThemeGetImagePath(std::wstring imageName, bool includeAppx)
	{
		std::wstring imagePath = L"";
		try
		{
			//Get setting theme style
			RADT_THEME_STYLE_ENUM themeStyle = ThemeGetStyle();

			//Check theme style and set image path
			if (themeStyle == RADT_THEME_STYLE_ENUM::Gray || themeStyle == RADT_THEME_STYLE_ENUM::Black)
			{
				//Gray or black theme
				imagePath = L"/Assets/" + imageName + L".png";
			}
			else
			{
				//White theme
				imagePath = L"/Assets/" + imageName + L"Dark.png";
			}

			//Include appx prefix
			if (includeAppx)
			{
				imagePath = L"ms-appx://" + imagePath;
			}

			//AVDebugWriteLine("Theme image path: " << imagePath);
		}
		catch (...) {}
		return imagePath;
	}

	void MainPage::ThemeAdjustStyle()
	{
		try
		{
			//Get setting theme style
			RADT_THEME_STYLE_ENUM themeStyle = ThemeGetStyle();

			//Apply theme style
			if (themeStyle == RADT_THEME_STYLE_ENUM::Gray)
			{
				//Gray theme
				SolidColorBrush colorGray = Application::Current().Resources().Lookup(box_value(L"ApplicationBlackBrush")).as<SolidColorBrush>();
				RequestedTheme(ElementTheme::Dark);
				Background(colorGray);
			}
			else if (themeStyle == RADT_THEME_STYLE_ENUM::Black)
			{
				//Black theme
				SolidColorBrush colorBlack = SolidColorBrush(Windows::UI::Colors::Black());
				RequestedTheme(ElementTheme::Dark);
				Background(colorBlack);
			}
			else
			{
				//White theme
				SolidColorBrush colorWhite = Application::Current().Resources().Lookup(box_value(L"ApplicationWhiteBrush")).as<SolidColorBrush>();
				RequestedTheme(ElementTheme::Light);
				Background(colorWhite);
			}

			AVDebugWriteLine(L"Adjusted theme style: " << (int)themeStyle);
		}
		catch (...) {}
	}
}