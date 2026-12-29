#pragma once
#include "pch.h"
#include "MainPage.h"

namespace winrt::RadeonTuner::implementation
{
	void MainPage::ValidateGroupSliders(const std::vector<Slider>& sliders, const Slider& sliderChanged, double offset)
	{
		try
		{
			//Check provided sliders
			if (sliders.empty() || sliderChanged == NULL)
			{
				AVDebugWriteLine("Failed to validate sliders, no sliders provided.");
				return;
			}

			//Get changed slider index
			int sliderChangedIndex = -1;
			for (size_t i = 0; i < sliders.size(); i++)
			{
				if (sliders[i] == sliderChanged)
				{
					sliderChangedIndex = (int)i;
					break;
				}
			}

			//Check changed slider index
			if (sliderChangedIndex < 0)
			{
				AVDebugWriteLine("Failed to validate sliders, invalid changed slider index.");
				return;
			}

			//Get minimum and maximum values
			double valueSliderMinimum = sliders.front().Minimum();
			double valueSliderMaximum = sliders.back().Maximum();
			double valueCurrentMinimum = valueSliderMinimum + sliderChangedIndex * offset;
			double valueCurrentMaximum = valueSliderMaximum - ((sliders.size() - 1) - sliderChangedIndex) * offset;

			//Get current and clamped values
			double valueCurrent = sliders[sliderChangedIndex].Value();
			double valueClamped = std::clamp(valueCurrent, valueCurrentMinimum, valueCurrentMaximum);

			//Update value of changed slider
			if (valueCurrent != valueClamped)
			{
				sliders[sliderChangedIndex].Value(valueClamped);
			}

			//Update values left of changed slider
			for (size_t i = sliderChangedIndex; i > 0; i--)
			{
				double valueLeft = sliders[i].Value() - offset;
				if (sliders[i - 1].Value() > valueLeft)
				{
					sliders[i - 1].Value(valueLeft);
				}
			}

			//Update values right of changed slider
			for (size_t i = sliderChangedIndex + 1; i < sliders.size(); i++)
			{
				double valueRight = sliders[i - 1].Value() + offset;
				if (sliders[i].Value() < valueRight)
				{
					sliders[i].Value(valueRight);
				}
			}
		}
		catch (...) {}
	}
}