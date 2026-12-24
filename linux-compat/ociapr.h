#pragma once
#include "oratypes.h"
typedef signed char eb1;
struct Lda_Def { ub2 v2_rc; ub2 ft; ub4 rpc; ub2 peo; ub1 fc; ub1 filler_1; ub2 rc; ub1 wrn; ub1 flg; sword rcs; ub4 peo2; ub1 filler_2[40]; };
typedef Lda_Def Cda_Def;
typedef Cda_Def cda_def;
#define HDA_SIZE 512
#define OCI_LM_DEF 0
#define INT_TYPE 3
#define FLOAT_TYPE 4
#define STRING_TYPE 5
#define VARCHAR2_TYPE 1
#define NUMBER_TYPE 2
#define DATE_TYPE 12
extern const char* oci_func_tab[];
extern "C" {
sword olog(Lda_Def *lda, ub1 *hda, text *uid, sword uidl, text *pswd, sword pswdl, text *conn, sword connl, ub4 mode);
sword ologof(Lda_Def *lda);
sword oopen(Cda_Def *cda, Lda_Def *lda, text *dbn, sword dbnl, sword arsize, text *uid, sword uidl);
sword oclose(Cda_Def *cda);
sword oparse(Cda_Def *cda, text *sqlstm, sb4 sqll, sword defflg, ub4 lngflg);
sword obndrn(Cda_Def *cda, sword sqlvnum, ub1 *progvar, sword progvl, sword ftype, sword scale, sb2 *indp, text *fmt, sword fmtl, sword rcode);
sword obndrv(Cda_Def *cda, text *sqlvar, sword sqlvl, ub1 *progvar, sword progvl, sword ftype, sword scale, sb2 *indp, text *fmt, sword fmtl, sword rcode);
sword odefin(Cda_Def *cda, sword pos, ub1 *buf, sword bufl, sword ftype, sword scale, sb2 *indp, text *fmt, sword fmtl, sword rcode, ub2 *rlen, ub2 *rcodep);
sword odescr(Cda_Def *cda, sword pos, sb4 *dbsize, sb2 *dbtype, sb1 *cbuf, sb4 *cbufl, sb4 *dsize, sb2 *prec, sb2 *scale, sb2 *nullok);
sword oexec(Cda_Def *cda);
sword ofetch(Cda_Def *cda);
sword oerhms(Lda_Def *lda, sb2 rcode, text *buf, sword bufsiz);
sword ocom(Lda_Def *lda);
sword orol(Lda_Def *lda);
sword osql3(Cda_Def *cda, text *sqlstm, sword sqll);
}
#define NO_DATA_FOUND 1403
#define FT_SELECT 4
extern "C" {
sword obndra(Cda_Def *cda, text *sqlvar, sword sqlvl, ub1 *progvar, sword progvl, sword ftype, sword scale, sb2 *indp, ub2 *alen, ub2 *arcode, ub4 maxsiz, ub4 *cursiz, text *fmt, sword fmtl, sword rcode);
sword oexn(Cda_Def *cda, sword iters, sword rowoff);
sword ofen(Cda_Def *cda, sword nrows);
}
