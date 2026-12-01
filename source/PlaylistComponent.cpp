/*
  ==============================================================================

    PlaylistComponent.cpp
    Author:  yong sheng

  ==============================================================================
*/


#include <JuceHeader.h>
#include "PlaylistComponent.h"

//==============================================================================


PlaylistComponent::PlaylistComponent(AudioFormatManager& _formatManager)
    : formatManager(_formatManager)
{
    //set up playlist library table 
    tableComponent.getHeader().addColumn("Track Title", 1, 250);
    tableComponent.getHeader().addColumn("Duration", 2, 100);
    tableComponent.getHeader().addColumn("Add to L", 3, 100);
    tableComponent.getHeader().addColumn("Add to R", 4, 100);
    tableComponent.getHeader().addColumn("Remove", 5, 100);
    tableComponent.setModel(this);
    addAndMakeVisible(tableComponent);

    //add search bar and listener
    addAndMakeVisible(searchBar);
    searchBar.addListener(this);
    //add label for search bar
    addAndMakeVisible(searchLabel);
    searchLabel.setText("Find Track: ", juce::dontSendNotification);

}

PlaylistComponent::~PlaylistComponent()
{
}


//==============================================================================
void PlaylistComponent::paint(juce::Graphics& g)
{
}

void PlaylistComponent::resized()
{
    double rowH = getHeight() / 8;
    double colW = getWidth() / 6;

    //position of search bar
    searchLabel.setBounds(0, 0, colW, rowH);
    searchBar.setBounds(colW, 0, colW * 5, rowH);
    //position of table
    tableComponent.setBounds(0, rowH, getWidth(), rowH * 7);

}


//==============================================================================
int PlaylistComponent::getNumRows()
{
    // length of filtered vector
    return interestedTitle.size(); 
}

void PlaylistComponent::paintRowBackground(Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
    {
        // colour background of row orange if selected
        g.fillAll(juce::Colours::cadetblue); 
    }
    else {
        //unselected rows will be of colour grey
        g.fillAll(juce::Colours::grey); 
    }
}

void PlaylistComponent::paintCell(Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
    // display track title on first column
    if (columnId == 1)
    {
        g.drawText(interestedTitle[rowNumber], 1, rowNumber, width - 4, height, Justification::centredLeft, true);
    }
    // display track duration on second column
    if (columnId == 2)
    {
        g.drawText(std::to_string(interestedDuration[rowNumber]) + "s", 1, rowNumber, width - 4, height, Justification::centredLeft, true);
    }
}

Component* PlaylistComponent::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate)
{
    // create the add to left button on the third column
    if (columnId == 3)
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{ "Add to Left " };
            String id{ std::to_string(rowNumber) };
            btn->setComponentID(id);
            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->setColour(TextButton::buttonColourId, juce::Colours::darkslategrey);
        }
    }
    // create the add to right button on the fourth column
    if (columnId == 4)
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{ "Add to Right " };
            // add 100 to id to allow buttons to be processed differently between channels
            String id{ std::to_string(rowNumber + 100) };
            btn->setComponentID(id);
            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->setColour(TextButton::buttonColourId, juce::Colours::darkslategrey);
        }
    }
    // create the remove from list button on the fifth column
    if (columnId == 5)
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{ "Remove" };
            // Offset ID for remove buttons
            String id{ std::to_string(rowNumber + 200) }; 
            btn->setComponentID(id);
            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->setColour(TextButton::buttonColourId, juce::Colours::red);
        }
    }
    return existingComponentToUpdate;
}


//==============================================================================
//AudioSource pure virtual functions
void PlaylistComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate) {}
void PlaylistComponent::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill) {}
void PlaylistComponent::releaseResources() {}


//==============================================================================
void PlaylistComponent::buttonClicked(Button* button)
{
    //get id of button 
    int id = std::stoi(button->getComponentID().toStdString());
    //if id is less than 100, it should be allocated to the left channel GUI player. 
    if (id < 100)
    {
        addToChannelList(interestedFiles[id], 0);
    }
    //if id is 100 of more, it should be allocated to the right chanel GUI player
    else if (id < 200)
    {
        addToChannelList(interestedFiles[id - 100], 1);
    }
    else // Remove button clicked
    {
        removeTrackFromPlaylist(id - 200);
    }
}

void PlaylistComponent::removeTrackFromPlaylist(int index)
{
    if (index >= 0 && index < interestedTitle.size())
    {
        trackTitles.erase(trackTitles.begin() + index);
        inputFiles.erase(inputFiles.begin() + index);
        trackDurations.erase(trackDurations.begin() + index);

        // Update displayed list
        interestedTitle = trackTitles;
        interestedFiles = inputFiles;
        interestedDuration = trackDurations;

        tableComponent.updateContent(); // Refresh UI
    }
}


//==============================================================================
bool PlaylistComponent::isInterestedInFileDrag(const StringArray& files)
{
    return true; // allows files to be dragged and dropped 
}

void PlaylistComponent::filesDropped(const StringArray& files, int x, int y)
{
    //only starts when files is dropped
    for (String filename : files)
    {
        //for each file URL, get filepath and file name 
        std::string filepath = String(filename).toStdString();
        std::size_t startPos = filepath.find_last_of("\\");
        std::size_t endPos = filepath.find_last_of(".");
        std::string extn = filepath.substr(endPos + 1, filepath.length() - endPos);
        std::string file = filepath.substr(startPos + 1, filepath.length() - startPos - extn.size() - 2);

        //update vectors for file details
        inputFiles.push_back(filepath);
        trackTitles.push_back(file);

        //compute adudio length of the file and update vectors for file details 
        getAudioLength(URL{ File{filepath} });

    }
    //Initialise interested titles as the full list. 
    //This will be updated when text is entered in the search bar
    interestedTitle = trackTitles;
    interestedFiles = inputFiles;

    //update the music library table to include added files 
    tableComponent.updateContent();
}


//==============================================================================
void PlaylistComponent::textEditorTextChanged(TextEditor& textEditor)
{
    //whenever the search box is modified, clear the vectors that will be used for the table 
    interestedTitle.clear();
    interestedDuration.clear();
    interestedFiles.clear();

    // start at position 0 of the library list and increase until the last element of the list
    int pos = 0;
    for (std::string track : trackTitles)
    {
        //check if the texts typed can be found in track title
        if (track.find(searchBar.getText().toStdString()) != std::string::npos)
        {
            //if a match is found, push the item in the vector used to display values in the table
            interestedTitle.push_back(trackTitles[pos]);
            interestedDuration.push_back(trackDurations[pos]);
            interestedFiles.push_back(inputFiles[pos]);
        }
        ++pos;
    }
    //update the contents of the table after looping
    tableComponent.updateContent();
}


//==============================================================================
// Add music file to list of the respective Left/Right channel's playlist
void PlaylistComponent::addToChannelList(std::string filepath, int side)
{
    if (side == 0) //left
    {
        playListL.push_back(filepath);
    }
    if (side == 1) //right
    {
        playListR.push_back(filepath);
    }
}

// get audio length metadata
void PlaylistComponent::getAudioLength(URL audioURL)
{
    double trackLen = 0.0;

    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));
    // good file
    if (reader != nullptr) 
    {
        std::unique_ptr<AudioFormatReaderSource> newSource(new AudioFormatReaderSource(reader, true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());
        // get length of audio
        double trackLen = transportSource.getLengthInSeconds(); 

        // add audio length to vector
        trackDurations.push_back(trackLen); 
    }

    //Initialise interested durations as the full list. 
    //This will be updated when text is entered in the search bar
    interestedDuration = trackDurations;
}