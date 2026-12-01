cmake_minimum_required(VERSION 4.3)
project(ENSC_251_coding_project)

set(CMAKE_CXX_STANDARD 14)

include_directories(Project/Deck)
include_directories(Project/Deck/Card)
include_directories(Project/GameManager)
include_directories(Project/Player)

add_executable(ENSC_251_coding_project
        Project/Deck/Card/card.cpp
        Project/Deck/deck.cpp
        Project/Deck/DeckManager.cpp
        Project/Deck/Card/card.hpp
        Project/Deck/Card/singularLinkedList.hpp
        Project/Deck/deck.cpp
        Project/Deck/DeckManager.cpp
        Project/Deck/deck.hpp
        Project/Deck/DeckManager.cpp
        Project/Deck/DeckManager.hpp
        Project/GameManager/GameManager.hpp
        Project/GameManager/GameRules.hpp
        Project/Player/Bot.cpp
        Project/Player/Bot.hpp
        Project/Player/player.hpp
        Project/Player/PlayHand.hpp
        Project/GameManager/GameRules.cpp
        Project/Tests/GameManager/GameMangerTests.cpp
        Project/Tests/GameManager/GameRulesTest.cpp
        Project/Tests/Player/playerTest.cpp
        Project/Tests/Player/PlayHandTest.cpp)

# Tests (doctest): run the ProjectTests configuration
add_executable(ProjectTests
        Project/Tests/testMain.cpp
        Project/Tests/TestHelper.cpp
        Project/Tests/Deck/Card/cardTest.cpp
        Project/Tests/Deck/deckTest.cpp
        Project/Tests/Deck/DeckManagerTest.cpp
        Project/Deck/Card/card.cpp
        Project/Deck/deck.cpp
        Project/Deck/DeckManager.cpp
        Project/Player/PlayHand.cpp
        Project/Tests/GameManager/GameMangerTests.cpp
        Project/Tests/Player/playerTest.cpp
        Project/Tests/Player/PlayHandTest.cpp)
target_include_directories(ProjectTests PRIVATE Project/Tests)
