#pragma once
#include "pch.h"
#include "MainPage.h"

namespace winrt::RadeonTuner::implementation
{
	double MainPage::ValidateSliderStepFrequencySnap(const Slider& sliderChanged, std::optional<double> valueCustom)
	{
		double valueCurrent = 0;
		try
		{
			//Check provided sliders
			if (sliderChanged == nullptr)
			{
				AVDebugWriteLine("Failed to validate slider step frequency, no sliders provided.");
				return valueCurrent;
			}

			//Get slider values
			if (valueCustom.has_value())
			{
				valueCurrent = valueCustom.value();
			}
			else
			{
				valueCurrent = sliderChanged.Value();
			}
			double valueStepFrequency = sliderChanged.StepFrequency();
			double valueSliderMinimum = sliderChanged.Minimum();
			double valueSliderMaximum = sliderChanged.Maximum();

			//Check step frequency
			if (valueStepFrequency <= 0)
			{
				return valueCurrent;
			}

			//Clamp between minimum and maximum
			double valueClamped = std::clamp(valueCurrent, valueSliderMinimum, valueSliderMaximum);

			//Calculate nearest snap value
			double valueSnappedStep = valueSliderMinimum + std::round((valueClamped - valueSliderMinimum) / valueStepFrequency) * valueStepFrequency;

			//Clamp to valid step values
			valueCurrent = std::clamp(valueSnappedStep, valueSliderMinimum, valueSliderMaximum);
		}
		catch (...) {}
		return valueCurrent;
	}

	void MainPage::ValidateSliderGrouped(const std::vector<Slider>& sliders, const Slider& sliderChanged, double offset)
	{
		try
		{
			//Check provided sliders
			if (sliders.empty() || sliderChanged == nullptr)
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
				//AVDebugWriteLine("Failed to validate sliders, invalid changed slider index.");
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

	void MainPage::textbox_SliderBindingConfirm_PreviewKeyUp(IInspectable const& sender, KeyRoutedEventArgs const& e)
	{
		try
		{
			//Fix also confirm textbox value on lost focus or add a confirmation button in the textbox?
			//Fix what about using a timer to delay this event for about 2 seconds to allow more time to type?

			//Check if enter was pressed
			if (e.Key() != Windows::System::VirtualKey::Enter)
			{
				return;
			}

			//Get textbox
			auto textBox = sender.as<TextBox>();

			//Get textbox binding
			auto bindingTextBox = textBox.GetBindingExpression(TextBox::TextProperty());

			//Get bound slider
			auto slider = bindingTextBox.DataItem().as<Slider>();

			//Get textbox value
			double valueTextBox = wstring_to_float(textBox.Text().c_str());

			//Validate textbox value
			double valueValid = ValidateSliderStepFrequencySnap(slider, valueTextBox);

			//Update slider value and trigger event
			slider.Value(valueValid);

			//AVDebugWriteLine(L"Changed slider to textbox value: " << valueValid);
		}
		catch (...) {}
	}
}