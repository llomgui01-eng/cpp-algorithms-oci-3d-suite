#ifndef NOYAU_BRIDGE_H
#define NOYAU_BRIDGE_H

#include <string>
#include <vector>

struct NoyauBenchRow {
    long id_ligne;
    std::string code_cat;
    std::string libelle;
    double montant;
};

namespace NoyauBridge {
    bool FetchBenchData(const char* user, const char* pass, const char* db,
                        const char* sql, std::vector<NoyauBenchRow>& out_rows);
}

#endif
