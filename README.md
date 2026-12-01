# OtoDecks – DJ Audio Player

A C++ DJ audio player application developed using the JUCE framework as part of the CM2005 Object Oriented Programming module.

OtoDecks provides a dual-deck audio playback interface with waveform visualisation, playlist management and playback controls. The project focuses on object-oriented programming, event handling and audio processing.

## Project Overview

OtoDecks is a desktop DJ audio player application inspired by professional DJ software such as Serato DJ Pro.

The application allows users to load audio tracks, manage playlists and control playback through an interactive graphical user interface.

## Features

- **Dual Audio Decks:** Separate left and right audio decks for loading and playing tracks.
- **Audio Playback Controls:** Play, stop and load controls for managing audio playback.
- **Waveform Visualisation:** Displays the waveform of loaded audio tracks and updates during playback.
- **Volume Control:** Adjustable volume using sliders.
- **Playback Speed Control:** Adjust playback speed between 0.5x and 2.0x.
- **Track Position Control:** Navigate through audio tracks using a position slider.
- **Playlist Management:** Add, remove and organise tracks for the left and right decks.
- **Search Functionality:** Search for specific tracks in the playlist.
- **Drag and Drop:** Load audio files through drag-and-drop functionality.
- **Track Information:** Display track titles and durations.
- **Up Next Queue:** View upcoming tracks in each deck.

## Technologies Used

- **Programming Language:** C++
- **Framework:** JUCE
- **IDE / Project Configuration:** JUCE Projucer
- **Concepts:** Object-Oriented Programming, Event Handling, GUI Development, Audio Processing and Multi-threading.

## Project Structure

```text
OtoDecks-DJ-Audio-Player/
│
├── Source/
│   ├── DeckGUI.cpp
│   ├── DeckGUI.h
│   ├── DJAudioPlayer.cpp
│   ├── DJAudioPlayer.h
│   ├── Main.cpp
│   ├── MainComponent.cpp
│   ├── MainComponent.h
│   ├── PlaylistComponent.cpp
│   ├── PlaylistComponent.h
│   ├── WaveformDisplay.cpp
│   ├── WaveformDisplay.h
│   └── Image assets/
│
├── OtoDecks.jucer
├── README.md
└── Screenshots/
```

## How to Run

This project uses the JUCE framework.

1. Install JUCE and open the Projucer application.
2. Open the `OtoDecks.jucer` project file.
3. Configure the JUCE module paths and an appropriate exporter for your development environment.
4. Generate the project files.
5. Open the generated project in a supported IDE.
6. Build and run the application.

**Note:** The JUCE framework and its modules are not included in this repository. Additional configuration may be required depending on your operating system and JUCE installation.

## What I Learned

Through this project, I gained practical experience in:

- Applying object-oriented programming principles in C++.
- Developing graphical user interfaces using the JUCE framework.
- Implementing audio playback and playback controls.
- Managing audio tracks using data structures.
- Handling user interactions through buttons, sliders and event listeners.
- Implementing playlist search and management functionality.
- Working with timers and periodic UI updates.
- Designing a user-friendly desktop application.

## Project Information

- **Project Name:** OtoDecks
- **Module:** CM2005 – Object Oriented Programming
- **Project Type:** Academic Software Development Project
- **Programming Language:** C++

---

Developed as part of my university coursework.
