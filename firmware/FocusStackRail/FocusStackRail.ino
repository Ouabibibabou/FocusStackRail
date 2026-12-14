#include "src/uno_board.h"

void setup() { rail::board::begin(); }
void loop()  { rail::board::poll(); }
