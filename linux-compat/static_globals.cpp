#include "stdafx.h"
#include "classb.h"
#include "cmaths.h"
#include "igraph.h"
#include "applirdbms.h"
#include "Process.h"
#include <cstdio>
#include <vector>
#include <cmath>
#include <chrono>

short     TMaillon::boucle   = 1;
TError*   TMatrice::MatErr   = NULL;
TMatrice* TMatrice::MatTmp   = NULL;
long      TObjApp::nb        = 0;
long      TObjApp::nxt       = 0;
long      TGraphNode::nxt    = 0;
long      TGraphArc::nxt     = 0;

using Clk = std::chrono::high_resolution_clock;
double ms(Clk::time_point a, Clk::time_point b) {
    return std::chrono::duration<double, std::milli>(b - a).count();
}

void log_res(FILE* f, const char* cat, const char* test, bool ok, double dt, const char* info) {
    printf("[%s] %-14s | %-34s | %8.2f ms | %s\n", ok ? "PASS" : "FAIL", cat, test, dt, info);
    fprintf(f, "| **%s** | %s | %s | %.2f ms | %s |\n", ok ? "PASS" : "FAIL", cat, test, dt, info);
    fflush(f);
}


TObjRDBMS::TObjRDBMS(){}
TObjRDBMS::~TObjRDBMS(){}
