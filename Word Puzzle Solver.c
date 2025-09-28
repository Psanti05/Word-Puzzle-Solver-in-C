// Author:
// Santiago Piovesanel Lain
// Feb. 21, 2024

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void readWordPuzzle(const int Size, char puzzle[][Size]);
char* readWord(int* wordSize);
void printWordPuzzle(const int Size, char puzzle[][Size]);
void printWord(char* word, const int wordSize);

void search(const int Size, char puzzle[][Size], const int wordSize,
            char* word);
bool inBounds(int row, int col, const int Size);
bool check1D(const int Size, char puzzle[][Size], const int wordSize,
             char* word, int row, int col, int dir);

int main(void) {
  const int Size = 20;
  char puzzle[Size][Size];
  readWordPuzzle(Size, puzzle);

  int wordSize = 0;
  char* word = readWord(&wordSize);
  printWordPuzzle(Size, puzzle);
  printf("The word you are looking for is\n");
  printWord(word, wordSize);
  printf("\n");

  printf("Do you want to search? (Y or N)\n");
  char isSearch;
  scanf(" %c", &isSearch);
  if (isSearch == 'Y' || isSearch == 'y') {
    search(Size, puzzle, wordSize, word);
  }
  free(word);
  return 0;
}

void search(const int Size, char puzzle[][Size], const int wordSize,
            char* word) {
  bool found = false;
  int row, col;
  int dir = 8;

  for (int i = 0; i < Size; i++) {
    if (found == true) {
      break;
    }
    for (int j = 0; j < Size; j++) {
      if (word[0] == puzzle[i][j]) {
        row = i;
        col = j;
        if (wordSize == 1) {
          found = true;
          break;
        }

        if (inBounds(row - 1, col, Size) == true &&
            word[1] == puzzle[i - 1][j]) {
          dir = 0;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row - 1, col + 1, Size) == true &&
            word[1] == puzzle[i - 1][j + 1]) {
          dir = 1;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row, col + 1, Size) == true &&
            word[1] == puzzle[i][j + 1]) {
          dir = 2;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row + 1, col + 1, Size) == true &&
            word[1] == puzzle[i + 1][j + 1]) {
          dir = 3;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row + 1, col, Size) == true &&
            word[1] == puzzle[i + 1][j]) {
          dir = 4;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row + 1, col - 1, Size) == true &&
            word[1] == puzzle[i + 1][j - 1]) {
          dir = 5;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row, col - 1, Size) == true &&
            word[1] == puzzle[i][j - 1]) {
          dir = 6;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
        if (inBounds(row - 1, col - 1, Size) == true &&
            word[1] == puzzle[i - 1][j - 1]) {
          dir = 7;
          if (check1D(Size, puzzle, wordSize, word, row, col, dir) == true) {
            found = true;
            break;
          }
        }
      }
    }
  }

  printWord(word, wordSize);
  if (found == true) {
    printf(" can be found at row , col = (%d, %d)", row + 1, col + 1);
    if (dir == 0) {
      printf(" in the north direction.");
    } else if (dir == 1) {
      printf(" in the north-east direction.");
    } else if (dir == 2) {
      printf(" in the east direction.");
    } else if (dir == 3) {
      printf(" in the south-east direction.");
    } else if (dir == 4) {
      printf(" in the south direction.");
    } else if (dir == 5) {
      printf(" in the south-west direction.");
    } else if (dir == 6) {
      printf(" in the west direction.");
    } else if (dir == 7) {
      printf(" in the north-west direction.");
    } else if (dir == 8) {
      printf(".");
    }
    printf("\n");
  } else {
    printf(" cannot be found!\n");
  }
}

bool inBounds(int row, int col, const int Size) {
  if (row < 0 || row >= Size || col < 0 || col >= Size) {
    return false;
  } else {
    return true;
  }
}

bool check1D(const int Size, char puzzle[][Size], const int wordSize,
             char* word, int row, int col, int dir) {
  bool found = true;
  bool check = true;

  if (dir == 0) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row - i, col, Size) == true &&
          word[i] == puzzle[row - i][col]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 1) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row - i, col + i, Size) == true &&
          word[i] == puzzle[row - i][col + i]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 2) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row, col + i, Size) == true &&
          word[i] == puzzle[row][col + i]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 3) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row + i, col + i, Size) == true &&
          word[i] == puzzle[row + i][col + i]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 4) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row + i, col, Size) == true &&
          word[i] == puzzle[row + i][col]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 5) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row + i, col - i, Size) == true &&
          word[i] == puzzle[row + i][col - i]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 6) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row, col - i, Size) == true &&
          word[i] == puzzle[row][col - i]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  } else if (dir == 7) {
    for (int i = 2; i < wordSize; i++) {
      if (inBounds(row - i, col - i, Size) == true &&
          word[i] == puzzle[row - i][col - i]) {
        check = true;
      } else {
        check = false;
      }

      if (check == false) {
        found = check;
      }
    }
  }

  return found;
}

char* readWord(int* wordSize) {
  char letter;

  printf("How many characters are there in the word?\n");
  scanf("%d", wordSize);
  scanf("%*c",
        NULL);  // this will prevent the \n from the wordPuzzle input to be read
  scanf("%*c",
        NULL);  // this will prevent the \n from the wordSize input to be read
  char* word = malloc(*wordSize * sizeof(char));

  printf("What is the word that you are looking for?\n");
  for (int i = 0; i < *wordSize; i++) {
    scanf("%c", &letter);
    word[i] = letter;
  }
  return word;
}

void readWordPuzzle(const int Size, char puzzle[][Size]) {
  printf("Please enter the word puzzle:\n");

  for (int i = 0; i < Size; i++) {
    for (int j = 0; j < Size; j++) {
      if (i == Size - 1 && j == Size - 1) {
        scanf("%c", &puzzle[i][j]);
      } else {
        scanf("%c ", &puzzle[i][j]);
      }
    }
  }
}

void printWordPuzzle(const int Size, char puzzle[][Size]) {
  printf("The word puzzle entered is");

  for (int i = 0; i < Size; i++) {
    printf("\n");
    for (int j = 0; j < Size; j++) {
      printf("%c ", puzzle[i][j]);
    }
  }
  printf("\n");
}

void printWord(char* word, const int wordSize) {
  for (int i = 0; i < wordSize; i++) {
    printf("%c", word[i]);
  }
}
