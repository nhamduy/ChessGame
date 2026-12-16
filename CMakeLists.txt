cmake_minimum_required(VERSION 3.15) 
project(ChessGame LANGUAGES CXX) 

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON) 
set(CMAKE_CXX_EXTENSIONS OFF) 

if (MSVC) 
    add_compile_options(/W4) 
else() 
    add_compile_options(-Wall -Wextra -Wpedantic) 
endif()     

add_executable(ChessGame 
    Position.cpp 
    GamePiece.cpp 
    King.cpp 
    Queen.cpp 
    Rook.cpp 
    Bishop.cpp 
    Knight.cpp 
    Pawn.cpp 
    Player.cpp 
    PieceFactory.cpp 
    RuleStrategy.cpp 
    Board.cpp 
    Move.cpp 
    Game.cpp 
    ReplayStorage.cpp 
    main.cpp 
)

target_include_directories(ChessGame PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)