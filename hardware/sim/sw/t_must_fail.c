// The harness itself is tested: this program reports a failure and must be reported as one.
#include "omni.h"
int main(int hart) { return hart == 0 ? 7 : 0; }
