/*
  ==============================================================================

    DeckGUI.h
    Author: Yong sheng

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"
#include "PlaylistComponent.h"

//==============================================================================
/*
*/
class DeckGUI    : public Component,
                   public Button::Listener, 
                   public Slider::Listener, 
                   public FileDragAndDropTarget, 
                   public Timer,
                   public TableListBoxModel
{
public:
    DeckGUI(DJAudioPlayer* player, 
           AudioFormatManager & 	formatManagerToUse,
           AudioThumbnailCache & 	cacheToUse, PlaylistComponent* playlistComponent, int sideToUse);
    ~DeckGUI();

    void paint (Graphics&) override;
    void resized() override;

     /** implement Button::Listener */
    void buttonClicked (Button *) override;

    /** implement Slider::Listener */
    void sliderValueChanged (Slider *slider) override;

    bool isInterestedInFileDrag (const StringArray &files) override;
    void filesDropped (const StringArray &files, int x, int y) override; 

    void timerCallback() override; 


    int getNumRows() override;

    /**Draws the background behind one of the rows in the table*/
    void paintRowBackground(Graphics&, int rowNumber, int width, int height, bool rowIsSelected) override;

    /**Draws one of the cells, used to input details in cells*/
    void paintCell(Graphics&, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;

private:
    LookAndFeel_V4 lookAndFeel;
    ImageButton  playButton;
    ImageButton stopButton;
    ImageButton loadButton;
  
    Slider volSlider; 
    Slider speedSlider;
    Slider posSlider;

    FileChooser fChooser{"Select a file"};

    //Add labels to sliders 
    Label volLabel;
    Label speedLabel;


    WaveformDisplay waveformDisplay;


    //Create table containing list of upcoming songs in the playlist
    TableListBox upNext;

    //Create player associated with the GUI
    DJAudioPlayer* player;

    //Create playlist component associated with the GUI
    PlaylistComponent* playlistComponent;

    //variable indicating side num associated with the GUI (0=Left, 1=Right)
    int side;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DeckGUI)
};
