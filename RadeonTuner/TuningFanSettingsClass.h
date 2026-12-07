#pragma once
#include "pch.h"

struct TuningFanSettings
{
	//Settings
	std::optional<std::wstring> DeviceId;
	std::optional<std::wstring> Application;
	AdlSettingInt CoreMin;
	AdlSettingInt CoreMax;
	AdlSettingInt MemoryTiming;
	AdlSettingInt MemoryEcc;
	AdlSettingInt MemoryMax;
	AdlSettingInt PowerLimit;
	AdlSettingInt PowerVoltage;
	AdlSettingInt PowerVoltage1;
	AdlSettingInt PowerVoltage2;
	AdlSettingInt PowerVoltage3;
	AdlSettingInt PowerTDC;
	AdlSettingInt FanSpeedMin;
	AdlSettingInt FanSpeedMax;
	AdlSettingInt FanZeroRpm;
	AdlSettingInt FanSpeed0;
	AdlSettingInt FanTemp0;
	AdlSettingInt FanSpeed1;
	AdlSettingInt FanTemp1;
	AdlSettingInt FanSpeed2;
	AdlSettingInt FanTemp2;
	AdlSettingInt FanSpeed3;
	AdlSettingInt FanTemp3;
	AdlSettingInt FanSpeed4;
	AdlSettingInt FanTemp4;

	//Custom
	AdlSettingInt KeepActive{ .Current = false, .Default = false };
	AdlSettingInt FanControlMode{ .Current = (int)FanControlModes::NoFanControl, .Default = (int)FanControlModes::NoFanControl };
	AdlSettingInt FanRangedCurve{ .Current = (int)FanRangedCurves::Linear, .Default = (int)FanRangedCurves::Linear };

	//Variables (No export)
	int FanZeroTemp = -1;
	bool FanSupport = false;
	bool TuningSupport = false;
	bool UsingProfile = false;

	//Functions (No export)
	bool Global()
	{
		return Application.has_value() && Application.value() == L"Global";
	}

	void SetCurrentToDefault()
	{
		//Settings
		CoreMin.Current = CoreMin.Default;
		CoreMax.Current = CoreMax.Default;
		MemoryTiming.Current = MemoryTiming.Default;
		MemoryEcc.Current = MemoryEcc.Default;
		MemoryMax.Current = MemoryMax.Default;
		PowerLimit.Current = PowerLimit.Default;
		PowerVoltage.Current = PowerVoltage.Default;
		PowerVoltage1.Current = PowerVoltage1.Default;
		PowerVoltage2.Current = PowerVoltage2.Default;
		PowerVoltage3.Current = PowerVoltage3.Default;
		PowerTDC.Current = PowerTDC.Default;
		FanZeroRpm.Current = FanZeroRpm.Default;
		FanSpeedMin.Current = FanSpeedMin.Default;
		FanSpeedMax.Current = FanSpeedMax.Default;
		FanSpeed0.Current = FanSpeed0.Default;
		FanTemp0.Current = FanTemp0.Default;
		FanSpeed1.Current = FanSpeed1.Default;
		FanTemp1.Current = FanTemp1.Default;
		FanSpeed2.Current = FanSpeed2.Default;
		FanTemp2.Current = FanTemp2.Default;
		FanSpeed3.Current = FanSpeed3.Default;
		FanTemp3.Current = FanTemp3.Default;
		FanSpeed4.Current = FanSpeed4.Default;
		FanTemp4.Current = FanTemp4.Default;
		//Custom
		KeepActive.Current = KeepActive.Default;
		FanControlMode.Current = FanControlMode.Default;
		FanRangedCurve.Current = FanRangedCurve.Default;
	}

	NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(TuningFanSettings, DeviceId, Application, CoreMin.Current, CoreMax.Current, MemoryTiming.Current, MemoryEcc.Current, MemoryMax.Current, PowerLimit.Current, PowerVoltage.Current, PowerVoltage1.Current, PowerVoltage2.Current, PowerVoltage3.Current, PowerTDC.Current, FanSpeedMin.Current, FanSpeedMax.Current, FanZeroRpm.Current, FanSpeed0.Current, FanTemp0.Current, FanSpeed1.Current, FanTemp1.Current, FanSpeed2.Current, FanTemp2.Current, FanSpeed3.Current, FanTemp3.Current, FanSpeed4.Current, FanTemp4.Current, KeepActive.Current, FanControlMode.Current, FanRangedCurve.Current)
};