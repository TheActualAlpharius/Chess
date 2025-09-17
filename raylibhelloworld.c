//MAKE:
//gcc -o raylibhelloworld.exe raylibhelloworld.c  -I include -L lib -lraylib -lgdi32 -lwinmm

#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
typedef struct {
  bool isPlayer;
  bool isGuy;
  bool isTile;
  int x;
  int y;
  int xRender, yRender;
  int speed;
  int turnCount;
  int health;
  Color colour;
} Entity;

typedef struct {
  int x;
  int y;
} Coord;

typedef struct {
  int currentTurnPointer;
  int actionPointIterator;
  bool stalled;
} TurnSystem;

enum Piece {
  PAWN = 1,
  BISHOP = 2,
  KNIGHT = 3,
  ROOK = 4,
  QUEEN = 5,
  KING = 6
};

typedef struct {
  bool white;
  enum Piece piece;
  int x;
  int y;
} ChessPiece;

const int squareSize = 64;
const int screenWidth = squareSize*8;
const int screenHeight = screenWidth;

void gridRender() {
  for(int x = 0; x < 8; x++) {
    for(int y = 0; y < 8; y++) {
      Color tileColour = ((x + y) % 2) ? BLUE : SKYBLUE;
      DrawRectangle(x*squareSize, y*squareSize, squareSize, squareSize, tileColour);
    }
  }
}

ChessPiece* setBoard(ChessPiece* board[8][8]) {
  ChessPiece* pieces = calloc(32, sizeof(ChessPiece));

  int rank = 0;
  for(int team = 0; team < 2; team++) {
    pieces[0+team] = (ChessPiece){
      .white = team,
      .piece = KING,
      .x = 4,
      .y = rank
    };
    board[4][rank] = &pieces[0+team];
    pieces[2+team] = (ChessPiece){
      .white = team,
      .piece = QUEEN,
      .x = 3,
      .y = rank
    };
    board[3][rank] = &pieces[2+team];
    pieces[4+team] = (ChessPiece){
      .white = team,
      .piece = BISHOP,
      .x = 2,
      .y = rank
    };
    board[2][rank] = &pieces[4+team];
    pieces[6+team] = (ChessPiece){
      .white = team,
      .piece = BISHOP,
      .x = 5,
      .y = rank
    };
    board[5][rank] = &pieces[6+team];
    pieces[8+team] = (ChessPiece){
      .white = team,
      .piece = KNIGHT,
      .x = 1,
      .y = rank
    };
    board[1][rank] = &pieces[8+team];
    pieces[10+team] = (ChessPiece){
      .white = team,
      .piece = KNIGHT,
      .x = 6,
      .y = rank
    };
    board[4][rank] = &pieces[0+team];
    pieces[12+team] = (ChessPiece){
      .white = team,
      .piece = BISHOP,
      .x = 0,
      .y = rank
    };
    board[0][rank] = &pieces[12+team];
    pieces[14+team] = (ChessPiece){
      .white = team,
      .piece = BISHOP,
      .x = 7,
      .y = rank
    };
    board[7][rank] = &pieces[14+team];
    team ? rank-- : rank++;
    for(int row = 0; row < 8; row++){
      pieces[16+row*2+team] = (ChessPiece){
        .white = team,
        .piece = PAWN,
        .x = row,
        .y = rank
      };
      board[row][rank] = &pieces[16+row*2+team];
    };
    rank = 7;
  }
  return pieces;
}

void loadImages(Texture2D *textures) {
  char *locations[12] = {
    "res/BPawn.png",
    "res/BBishop.png",
    "res/BKnight.png",
    "res/BRook.png",
    "res/BQueen.png",
    "res/BKing.png",
    "res/WPawn.png",
    "res/WBishop.png",
    "res/WKnight.png",
    "res/WRook.png",
    "res/WQueen.png",
    "res/WKing.png",
  };
  for(int i = 0; i < 12; i++) {
   Image img = LoadImage(locations[i]);
    textures[i] = LoadTextureFromImage(img);
    UnloadImage(img); 
  }


}

void piecesRender(ChessPiece* pieces, Texture2D *textures) {
  for(int i = 0; i < 32; i++) {
    if(pieces[i].piece != 0) {
      int textureIndex = pieces[i].piece - 1 + (pieces[i].white * 6);
      DrawTexture(textures[textureIndex], pieces[i].x*squareSize, pieces[i].y*squareSize, WHITE);
    }
  }
}

Coord* handleInput(ChessPiece* board[8][8], Coord* toHighlight) {
  if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
    int x, y = GetMouseX() / 10, GetMouseY() / 10;
    ChessPiece* clicked = board[x][y];
    if(!clicked) return;
    Coord* toHighlight = possibleMoves(clicked);
    
  }
}

bool onBoard(int x, int y) {
  return x >= 0 && x < 8 && y >= 0 && y < 8;
}

Coord* possibleMoves(ChessPiece* piece, ChessPiece* board[8][8]) {
  Coord* moves;
  int c = 0;
  int y, x;
  switch (piece->piece) {
    case PAWN:
      
      break;
    case KNIGHT: {
      moves = calloc(9, sizeof(Coord));
      int xMove = 1;
      int yMove = 2;
      for(int k = 0; k < 2; k++) {        
        for(int i = -1; i <= 1; i+=2) {
          for(int j = -1; j <= 1; i+=2) {
            int nextX = piece->x+i*xMove;
            int nextY = piece->y+j*yMove;
            if(!onBoard(nextX, nextY)) {
              continue;
            }
            if(board[nextX][nextY] && board[nextX][nextY]->white != piece->white) {
              moves[c] = (Coord){.x = piece->x+i*xMove, .y = piece->y+j*yMove};
              c++;
            }
          }
        }
        xMove = 2;
        yMove = 1;
      }
      moves[8] = (Coord){0};
      break;
    }
    case KING:
      moves = calloc(9, sizeof(Coord));
      for(int x = -1; x < 2; x++) {
        for(int y = -1; y < 2; y++) {
          if(!board[piece->x+x][piece->y+y] || board[piece->x+x][piece->y+y]->white != piece->white) {
            moves[c] = (Coord){ .x = piece->x+x, .y = piece->y+y };
            c++;
          }
        }
      }
      moves[8] = (Coord){0};
      break;
    case ROOK:
      moves = calloc(15, sizeof(Coord));
      //scan positive x
      x = piece->x + 1;
      y = piece->y;
      while(x < 8) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }        
        if(board[x][y]) {
          break;
        }
        x++;
      }
      //scan negative x
      x = piece->x - 1;
      while(x >= 0) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }
        if(board[x][y]) {
          break;
        }
        x--;
      }
      //scan positive y
      x = piece->x;
      y = piece->y + 1;
      while(y < 8) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }
        if(board[x][y]) {
          break;
        }
        y++;
      }
      //scan negative y
      y = piece->y - 1;
      while(y >= 0) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }
        if(board[x][y]) {
          break;
        }
        y--;
      }
      moves[c] = (Coord){0};
      break;
    case BISHOP:
      moves = calloc(16, sizeof(Coord));
      //scan +x +y
      //scan +x -y
      //scan -x +y
      //scan -x -y
      int x = piece->x;
      int y = piece->y;
      for(int xShift = -1; xShift < 2; xShift+=2) {
        for(int yShift = -1; yShift < 2; yShift+=2) {
          while(x > 0 && x < 8 &&
                y > 0 && y < 8) {
            x += xShift;
            y += yShift;
            if(!board[x][y] || board[x][y]->white != piece->white) {
              moves[c] = (Coord){ .x = x, .y = y };
              c++;  
            }
            if(board[x][y]){
              break;
            }
          }
        }
      }
      moves[c] = (Coord){0};
      break;
    case QUEEN:
      moves = calloc(32, sizeof(Coord));
      //scan positive x
      x = piece->x + 1;
      y = piece->y;
      while(x < 8) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }
        if(board[x][y]) {
          break;
        }
        x++;
      }
      //scan negative x
      x = piece->x - 1;
      while(x >= 0) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }
        if(board[x][y]) {
          break;
        }
        x--;
      }
      //scan positive y
      x = piece->x;
      y = piece->y + 1;
      while(y < 8) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        }
        if(board[x][y]) {
          break;
        }
        y++;
      }
      //scan negative y
      y = piece->y - 1;
      while(y >= 0) {
        if(!board[x][y] || board[x][y]->white != piece->white) {
          moves[c] = (Coord){ .x = x, .y = y };
          c++;  
        };
        if(board[x][y]) {
          break;
        }
        y--;
      }
      //scan +x +y
      //scan +x -y
      //scan -x +y
      //scan -x -y
      x = piece->x;
      y = piece->y;
      for(int xShift = -1; xShift < 2; xShift+=2) {
        for(int yShift = -1; yShift < 2; yShift+=2) {
          while(x > 0 && x < 8 &&
                y > 0 && y < 8) {
            x += xShift;
            y += yShift;
            if(!board[x][y] || board[x][y]->white != piece->white) {
              moves[c] = (Coord){ .x = x, .y = y };
              c++;  
            }
            if(board[x][y]){
              break;
            }
          }
        }
      }
      moves[c] = (Coord){0};
  }
  //strip moves that are on ally pieces
  int i = 0;
  
  
  return moves;
}

enum GameState {
  WHITETURN,
  BLACKTURN,
  WHITEWIN,
  BLACKWIN,
};

int main() {

  bool win = true;
  InitWindow(screenWidth, screenHeight, "raylib basic window");
  SetTargetFPS(60);
  Texture2D textures[12];
  loadImages(textures);
  
  ChessPiece* board[8][8];
  ChessPiece* pieces = setBoard(board);
  
  
  while (!WindowShouldClose()) {
    
    
    ClearBackground(RAYWHITE);
    gridRender();
    
    piecesRender(pieces, textures);

    EndDrawing();
  }
  free(pieces);
  CloseWindow();
  return 0;
}



