/*
  ==============================================================================

    DeckGUI.cpp
  
    Author: yong sheng

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"
#include "../JuceLibraryCode/BinaryData.h"

//==============================================================================
DeckGUI::DeckGUI(DJAudioPlayer* _player, 
                AudioFormatManager & 	formatManagerToUse,
                AudioThumbnailCache & 	cacheToUse, PlaylistComponent* _playlistComponent, int sideToUse
           ) : player(_player), 
               waveformDisplay(formatManagerToUse, cacheToUse), playlistComponent(_playlistComponent), side(sideToUse)
{
    
    // setting the button as a image
    Image playImage = ImageFileFormat::loadFrom(BinaryData::playbutton_png, BinaryData::playbutton_pngSize);
    playButton.setImages(false, true, true, playImage, 1.0f, Colours::lightblue, {}, 1.0f, Colours::lightblue, {}, 1.0f, Colours::lightblue);
    
    Image stopImage = ImageFileFormat::loadFrom(BinaryData::pause_png, BinaryData::pause_pngSize);
    stopButton.setImages(false, true, true, stopImage, 1.0f, Colours::lightblue, {}, 1.0f, Colours::lightblue, {}, 1.0f, Colours::lightblue);
    
    Image loadImage = ImageFileFormat::loadFrom(BinaryData::next_png, BinaryData::next_pngSize);
    loadButton.setImages(false, true, true, loadImage, 1.0f, Colours::lightblue, {}, 1.0f, Colours::lightblue, {}, 1.0f, Colours::lightblue);


    //add buttons and listeners for each GUI  
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(loadButton);
    playButton.addListener(this);
    stopButton.addListener(this);
    loadButton.addListener(this);

    //add sliders, add labels, and add listeners to them for each GUI
    addAndMakeVisible(posSlider);
    posSlider.addListener(this);
    posSlider.setSliderStyle(Slider::SliderStyle::LinearHorizontal);
    posSlider.setRange(0.0, 1.0);
    posSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);

    addAndMakeVisible(volSlider);
    volSlider.addListener(this);
    volSlider.setRange(0.0, 1.0);
    volSlider.setValue(0.5); //default volume half of max vol
    volSlider.setSliderStyle(Slider::SliderStyle::LinearBarVertical);
    volSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible(volLabel);
    volLabel.setText("Volume", juce::dontSendNotification);
    volLabel.attachToComponent(&volSlider, false);
    volLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(speedSlider);
    // Change speed slider to a horizontal slider
    speedSlider.setSliderStyle(Slider::LinearHorizontal);

    // Show a text box below the slider to display values
    speedSlider.setTextBoxStyle(Slider::TextBoxBelow, false, 50, 20);

    // Set a custom color scheme
    speedSlider.setColour(Slider::trackColourId, juce::Colours::darkgrey); 
    speedSlider.setColour(Slider::thumbColourId, juce::Colours::aqua); 
    speedSlider.setColour(Slider::backgroundColourId, juce::Colours::black); 

    // Adjust range for better control
    speedSlider.setRange(0.5, 2.0, 0.1);
    speedSlider.setValue(1.0);
    speedSlider.setSkewFactor(0.5);

    // Add labels to indicate speed levels
    speedSlider.setTextValueSuffix("x");
    speedSlider.setNumDecimalPlacesToDisplay(1);


    addAndMakeVisible(speedLabel);
    speedLabel.setText("Speed ", juce::dontSendNotification);
    speedLabel.attachToComponent(&speedSlider, false);
    speedLabel.setJustificationType(juce::Justification::centred);


    //set colour scheme for sliders 
    getLookAndFeel().setColour(juce::Slider::thumbColourId, juce::Colours::mediumspringgreen); //dial
    getLookAndFeel().setColour(juce::Slider::trackColourId, juce::Colours::lightslategrey); //body
    getLookAndFeel().setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::lightslategrey); //body

    //add waveform to each GUI
    addAndMakeVisible(waveformDisplay);

    //add list of songs to be played next
    upNext.getHeader().addColumn("Next Song", 1, 100);
    upNext.setModel(this);
    addAndMakeVisible(upNext);

    //start tread calling 10 times per second (once every 0.1 sec) 
    startTimer(100);

}

DeckGUI::~DeckGUI()
{
    stopTimer();
    //setLookAndFeel(nullptr);
}

void DeckGUI::paint (Graphics& g)
{
 
}

void DeckGUI::resized()
{

    double rowH = getHeight() / 6;
    double colW = getWidth() / 4;

   
    volSlider.setBounds(0, 0 +20, colW, rowH * 3 - 30);

    speedSlider.setBounds(colW, rowH *2 -30, colW * 1.5, rowH * 2 - 30);
    upNext.setBounds(colW * 2.5, rowH * 2 -50, colW * 1.5 - 20, rowH * 2);

    playButton.setBounds(colW + 10, 0, colW - 10, rowH - 20);
    stopButton.setBounds(colW * 2 + 10, 0, colW - 10, rowH - 20);
    loadButton.setBounds(colW * 3 + 10, 0, colW - 10, rowH - 20);
    

    posSlider.setBounds(0, rowH * 3, getWidth(), rowH);

    waveformDisplay.setBounds(0, rowH * 4, getWidth(), rowH * 2);


    
}

void DeckGUI::buttonClicked(Button* button)
{
    if (button == &playButton)
    {
        player->start();
    }
    if (button == &stopButton)
    {
        player->stop();
    }
    if (button == &loadButton)
    {
        //load button for left side
        if (side == 0 && playlistComponent->playListL.size() > 0) 
        {
            //get URL to first song of Left playlist
            URL fileURL = URL{ File{playlistComponent->playListL[0]} };
            //load the first URL 
            player->loadURL(fileURL);
            //display the waveforms
            waveformDisplay.loadURL(fileURL);
            //remove first URL of the Left playlist
            playlistComponent->playListL.erase(playlistComponent->playListL.begin());
        }

        //load button for right side
        if (side == 1 && playlistComponent->playListR.size() > 0)
        {
            //get URL to first song of playlist
            URL fileURL = URL{ File{playlistComponent->playListR[0]} };
            //load the first URL 
            player->loadURL(fileURL);
            //display the waveforms
            waveformDisplay.loadURL(fileURL);
            //remove first URL of the Right playlist
            playlistComponent->playListR.erase(playlistComponent->playListR.begin()); //remove first element
        }
        else
        {
            //starts player each time button labeled next is clicks
            player->start(); 
        }
    }

    //refresh up next table whenever a button is clicked
    upNext.updateContent();
}

void DeckGUI::sliderValueChanged (Slider *slider)
{
    if (slider == &volSlider)
    {
        player->setGain(slider->getValue());
    }

    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
    
}

bool DeckGUI::isInterestedInFileDrag (const StringArray &files)
{
  return true; 
}

void DeckGUI::filesDropped (const StringArray &files, int x, int y)
{
  if (files.size() == 1)
  {
    player->loadURL(URL{File{files[0]}});
  }
}

//==============================================================================
int DeckGUI::getNumRows()
{
    //check no of songs added
    if (side == 0) //left
    {
        return playlistComponent->playListL.size();
    }
    if (side == 1) //right
    {
        return playlistComponent->playListR.size();
    }
}

void DeckGUI::paintRowBackground(Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
    g.fillAll(juce::Colours::mediumspringgreen);
}

void DeckGUI::paintCell(Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
    std::string filepath = "";

    // get file path based on which side of the player
    if (side == 0) //left
    {
        filepath = playlistComponent->playListL[rowNumber];
    }
    if (side == 1) //right
    {
        filepath = playlistComponent->playListR[rowNumber];
    }

    // extracting file name  
    std::size_t startPos = filepath.find_last_of("\\");
    std::size_t EndPos = filepath.find_last_of(".");
    std::string extn = filepath.substr(EndPos + 1, filepath.length() - EndPos);
    std::string file = filepath.substr(startPos + 1, filepath.length() - startPos - extn.size() - 2);

    //draw file name to each cell
    g.drawText(file, 1, rowNumber, width - 4, height, Justification::centredLeft, true);
}


void DeckGUI::timerCallback()
{
    waveformDisplay.setPositionRelative(
        player->getPositionRelative());
}


    

