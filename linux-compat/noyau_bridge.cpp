#include "noyau_bridge.h"

extern "C" {
    typedef void (*NoyauRowCallback)(long id_ligne, const char* code_cat, const char* libelle, double montant, void* user_data);
    int noyau_fetch_bench_c(const char* user, const char* pass, const char* db,
                            const char* sql, NoyauRowCallback cb, void* user_data);
}

static void on_row_received(long id_ligne, const char* code_cat, const char* libelle, double montant, void* user_data) {
    auto* rows = static_cast<std::vector<NoyauBenchRow>*>(user_data);
    rows->push_back(NoyauBenchRow{id_ligne, code_cat ? code_cat : "", libelle ? libelle : "", montant});
}

namespace NoyauBridge {

bool FetchBenchData(const char* user, const char* pass, const char* db,
                    const char* sql, std::vector<NoyauBenchRow>& out_rows) {
    out_rows.clear();
    out_rows.reserve(50000);
    return noyau_fetch_bench_c(user, pass, db, sql, &on_row_received, &out_rows) == 0;
}

}
