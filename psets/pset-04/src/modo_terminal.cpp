#include "modo_terminal.h"
#include "terminal.h"
ModoTerminal::ModoTerminal() { activarModoCrudo(); }
ModoTerminal::~ModoTerminal() { restaurarTerminal(); }
