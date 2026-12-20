/****************************************************************************/
/*																			*/
/*					REQUETES DBA UTILES										*/
/*							et												*/
/*				REQUETES système à CONNAITRE								*/
/*							et												*/
/*		Variables Globales Utiles Au Module d'Accès SGBD					*/
/*																			*/
/****************************************************************************/

//////////////////////////////////////////////////////////////////////////////
// Tableau des libéllés correspondants aux codes ci dessus.					//
// Voir dans "applirdbms.h" pour les defines correspondants.				//
//																			//
// Il y a une entrée par code, ce qui permet d'afficher en clair le motif	//
// de l'erreur OCI lorsqu'elle se produit et ceci, indépendamment du message//
// d'erreur ORACLE que l'on peut aussi afficher.							//
//////////////////////////////////////////////////////////////////////////////
char	*oci_all_func[N_OCI_FUNCTIONS] = {
	"NOT_AN_OCI",
	"CREATE_TABLE",
	"SET_ROLE",
	"INSERT",
	"SELECT",
	"UPDATE",
	"DROP_ROLE",
	"DROP_VIEW",
	"DROP_TABLE",
	"DELETE",
	"CREATE_VIEW",
	"DROP_USER",
	"CREATE_ROLE",
	"CREATE_SEQUENCE",
	"ALTER_SEQUENCE",
	"DROP_SEQUENCE",
	"CREATE_SCHEMA",
	"CREATE_CLUSTER",
	"CREATE_USER",
	"CREATE_INDEX",
	"DROP_INDEX",
	"DROP_CLUSTER",
	"VALIDATE_INDEX",
	"CREATE_PROCEDURE",
	"ALTER_PROCEDURE",
	"ALTER_TABLE",
	"EXPLAIN",
	"GRANT",
	"REVOQUE",
	"CREATE_SYNONYM",
	"DROP_SYNONYM",
	"ALTER_SYSTEM_SWITCH_LOG",
	"SET_TRANSACTION",
	"PL_SQL_EXECUTE",
	"LOCK_TABLE",
	"NOT_USED_1",
	"RENAME",
	"COMMENT",
	"AUDIT",
	"NOAUDIT",
	"ALTER_INDEX",
	"CREATE_EXTERNAL_DATABASE",
	"DROP_EXTERNAL_DATABASE",
	"CREATE_DATABASE",
	"ALTER_DATABASE",
	"CREATE_ROLLBACK_SEGMENT",
	"ALTER_ROLLBACK_SEGMENT",
	"DROP_ROLLBACK_SEGMENT",
	"CREATE_TABLESPACE",
	"ALTER_TABLESPACE",
	"DROP_TABLESPACE",
	"ALTER_SESSION",
	"ALTER_USER",
	"COMMIT",
	"ROLLBACK",
	"SAVEPOINT",
	"CREATE_CONTROL_FILE",
	"ALTER_TRACING",
	"CREATE_TRIGGER",
	"ALTER_TRIGGER",
	"DROP_TRIGGER",
	"ANALYZE_TABLE",
	"ANALYZE_INDEX",
	"ANALYZE_CLUSTER",
	"CREATE_PROFILE",
	"DROP_PROFILE",
	"ALTER_PROFILE",
	"DROP_PROCEDURE",
	"NOT_USED_2",
	"ALTER_RESOURCE_COST",
	"CREATE_SNAPSHOT_LOG",
	"ALTER_SNAPSHOT_LOG",
	"DROP_SNAPSHOT_LOG",
	"CREATE_SNAPSHOT",
	"ALTER_SNAPSHOT",
	"DROP_SNAPSHOT"
};



/****************************************************************************/
/****************************************************************************/
/*																			*/
/*					REQUETES DBA UTILES										*/
/*							et												*/
/*				REQUETES système à CONNAITRE								*/
/****************************************************************************/

/****************************************************************************/
/****************************************************************************/

/****************************************************************************/
/* Requête qui liste les caractéristiques mémoire pour chaque TABLESPACE:	*/
/* - Nom du TABLESPACE.														*/
/* - Nombre de fichiers composant le TABLESPACE.							*/
/* - Nombre de blocks au TOTAL pour ce TABLESPACE							*/
/* - Nombre de blocs LIBRES pour chaque TABLESPACE							*/
/* - Pourcentage libre.														*/
/****************************************************************************/
char *dba01	=
"SELECT \
  s.tablespace_name Name, \
  count(distinct f.file_name) as Datafiles, \
  1+ count(distinct f.file_name)*SUM(f.blocks) / COUNT(s.tablespace_name) as TotalBlocks, \
  SUM(s.blocks)/count(distinct f.file_name) as FreeBlocks, \
  ROUND(100 * (SUM(s.blocks)/count(distinct f.file_name))/ \
  (count(distinct f.file_name)*SUM(f.blocks) / COUNT(s.tablespace_name)), 2) as PcFree \
FROM dba_free_space s, dba_data_files f WHERE \
  s.tablespace_name = f.tablespace_name \
GROUP BY s.tablespace_name";

/****************************************************************************/
/* Récupérer la description des colonnes d'une TABLE:						*/
/****************************************************************************/
char *dba02	=
"SELECT \
  COLUMN_NAME,\
  DATA_TYPE,\
  DATA_LENGTH,\
  DATA_PRECISION,\
  DATA_SCALE,\
  NULLABLE,\
  COLUMN_ID,\
  DATA_DEFAULT FROM all_tab_columns WHERE \
  table_name='%s' and owner='%s' ORDER BY COLUMN_ID";

/****************************************************************************/
/* Recupération de la description d'une ou plusieurs CONTRAINTES sur une ou	*/
/* plusieurs TABLES.														*/
/****************************************************************************/
char *dba03	=
"SELECT \
  OWNER,\
  CONSTRAINT_NAME,\
  CONSTRAINT_TYPE,\
  TABLE_NAME,\
  SEARCH_CONDITION,\
  R_OWNER,\
  R_CONSTRAINT_NAME,\
  DELETE_RULE,\
  STATUS,\
  DEFERRABLE,\
  DEFERRED,\
  VALIDATED,\
  GENERATED,\
  BAD,\
  LAST_CHANGE,\
  NULL as LstCol,\
  NULL as LstFK,\
  NULL as ReqCreate \
FROM DBA_CONSTRAINTS WHERE \
  TABLE_NAME LIKE '%s' AND CONSTRAINT_NAME LIKE '%s' AND OWNER='%s' \
ORDER BY \
  CONSTRAINT_NAME, CONSTRAINT_TYPE";


/****************************************************************************/
/* Apparamment idem dba3													*/
/****************************************************************************/
char *db04	=
"SELECT \
  OWNER,\
  CONSTRAINT_NAME,\
  CONSTRAINT_TYPE,\
  TABLE_NAME,\
  SEARCH_CONDITION,\
  R_OWNER,\
  R_CONSTRAINT_NAME,\
  DELETE_RULE,\
  STATUS,\
  DEFERRABLE,\
  DEFERRED,\
  VALIDATED,\
  GENERATED,\
  BAD,\
  LAST_CHANGE,\
  NULL as LstCol,\
  NULL as LstFK,\
  NULL as ReqCreate \
FROM DBA_CONSTRAINTS WHERE \
  TABLE_NAME='%s' AND OWNER='%s' AND CONSTRAINT_NAME LIKE '%s' \
ORDER BY \
  CONSTRAINT_NAME, CONSTRAINT_TYPE";

/****************************************************************************/
/* Recupération de la description d'un ou plusieurs INDEXS sur une ou		*/
/* plusieurs TABLES et OWNERS.												*/
/****************************************************************************/
char * dba05	=
"SELECT \
  OWNER,\
  INDEX_NAME,\
  INDEX_TYPE,\
  TABLE_OWNER,\
  TABLE_NAME,\
  TABLE_TYPE,\
  UNIQUENESS,\
  TABLESPACE_NAME,\
  INI_TRANS,\
  MAX_TRANS,\
  INITIAL_EXTENT,\
  NEXT_EXTENT,\
  MIN_EXTENTS,\
  MAX_EXTENTS,\
  PCT_INCREASE,\
  PCT_THRESHOLD,\
  INCLUDE_COLUMN,\
  FREELISTS,\
  FREELIST_GROUPS,\
  PCT_FREE,\
  LOGGING,\
  BLEVEL,\
  LEAF_BLOCKS,\
  DISTINCT_KEYS,\
  AVG_LEAF_BLOCKS_PER_KEY,\
  AVG_DATA_BLOCKS_PER_KEY,\
  CLUSTERING_FACTOR,\
  STATUS,\
  NUM_ROWS,\
  SAMPLE_SIZE,\
  LAST_ANALYZED,\
  DEGREE,\
  INSTANCES,\
  PARTITIONED,\
  TEMPORARY,\
  GENERATED,\
  BUFFER_POOL,\
  NULL as LstColumns,\
  NULL as ReqCreate \
FROM DBA_INDEXES WHERE \
  TABLE_NAME='%s' AND TABLE_OWNER='%s' AND OWNER='%s' AND \
  INDEX_NAME LIKE '%s' ORDER BY \
  INDEX_NAME, INDEX_TYPE";


/****************************************************************************/
/* Récupération des colonnes sur CONSTRAINTS.								*/
/****************************************************************************/
char *dba06	=
"SELECT \
  OWNER,\
  CONSTRAINT_NAME,\
  TABLE_NAME,\
  COLUMN_NAME,\
  POSITION \
FROM dba_cons_columns WHERE \
  CONSTRAINT_NAME='%s' AND TABLE_NAME LIKE '%s' AND OWNER='%s' \
ORDER BY POSITION";

/****************************************************************************/
/* Récupération des colonnes sur INDEXES.									*/
/****************************************************************************/
char *dba07	=
"SELECT \
  INDEX_OWNER,\
  INDEX_NAME,\
  TABLE_OWNER,\
  TABLE_NAME,\
  COLUMN_NAME,\
  COLUMN_POSITION,\
  COLUMN_LENGTH \
FROM dba_ind_columns WHERE INDEX_NAME='%s' AND TABLE_NAME='%s' AND TABLE_OWNER='%s' \
  ORDER BY COLUMN_POSITION";


/****************************************************************************/
/****************************************************************************/


/****************************************************************************/
/* Création d'un RollBack Segment:											*/
/****************************************************************************/
char *dba08	=
"CREATE PUBLIC ROLLBACK SEGMENT RBS1 TABLESPACE RBS_H8051 \
 STORAGE ( \
   INITIAL 5120K \
   NEXT 5120K \
   OPTIMAL 10240K \
   MINEXTENTS 2 \
   MAXEXTENTS 2147483645); \
 ALTER ROLLBACK SEGMENT RBS ONLINE;";

/****************************************************************************/
/* Add RollBack Segment:													*/
/****************************************************************************/
char *dba09	= "CREATE ROLLBACK SEGMENT NEWROLL TABLESPACE TFINANCE";

/****************************************************************************/
/* Add Datafile:															*/
/****************************************************************************/
char *dba10 = "ALTER TABLESPACE TFINANCE ADD DATAFILE 'FILE1' SIZE 500K AUTOEXTEND ON NEXT 100K";
char *dba11 =
"ALTER TABLESPACE TFINANCE ADD DATAFILE 'FILE1' SIZE 500K REUSE \
 AUTOEXTEND ON NEXT 100K";	/* Idem mais en réutilisant un fichier existant.*/

/****************************************************************************/
/* Création d'une séquence:													*/
/****************************************************************************/
char *dba12 =
"CREATE SEQUENCE SEQUENCE_NAME INCREMENT BY 1 \
 MAXVALUE 1000000 \
 MINVALUE 1 NOCYCLE CACHE 20 NOORDER";

/****************************************************************************/
/* Création d'un DBLINK avec "Connected user" par défaut:					*/
/****************************************************************************/
char *dba13 ="CREATE PUBLIC DATABASE LINK DBLNK_NAME  USING 'B805'";

/****************************************************************************/
/* Création d'un DBLINK avec "Connected user" par défaut:					*/
/****************************************************************************/
char *dba14 ="CREATE PUBLIC DATABASE LINK DBLNK_NAME  USING 'B805'";
/****************************************************************************/
/* Création d'un DBLINK avec "Current user" par défaut:						*/
/****************************************************************************/
char *dba15 ="CREATE PUBLIC DATABASE LINK DBLNK_NAME CONNECT TO CURRENT_USER USING 'B805'";

/****************************************************************************/
/* Création d'un DBLINK avec "User précisé":								*/
/****************************************************************************/
char *dba16 =
"CREATE PUBLIC DATABASE LINK DBLNK_NAME CONNECT TO OPS$DSTTEXP IDENTIFIED BY DSTT USING 'B805'";

/****************************************************************************/
/* Création d'un INDEX CLUSTER:												*/
/* Si c'est un HASH CLUSTER, on enlève le "INDEX" en fin de requête.		*/
/****************************************************************************/
char *dba17 =
"CREATE CLUSTER CLNAME( \
  COL1 NUMBER, \
  COL2 VARCHAR2(10)) \
 TABLESPACE SYSTEM \
 PCTFREE 0 PCTUSED 50 INITRANS 2 MAXTRANS 255 \
 STORAGE ( INITIAL 50K NEXT 124K MINEXTENTS 1 MAXEXTENTS 121 PCTINCREASE 50) INDEX";

/****************************************************************************/
/* Création d'un HASH CLUSTER:												*/
/* Si c'est un HASH CLUSTER, on enlève le "INDEX" en fin de requête.		*/
/****************************************************************************/
char *dba18 =
"CREATE CLUSTER CLNAME (\
  COL1 NUMBER, \
  COL2 VARCHAR2(10)) \
  TABLESPACE SYSTEM \
  PCTFREE 0 PCTUSED 50 INITRANS 2 MAXTRANS 255 \
  STORAGE ( INITIAL 50K NEXT 124K MINEXTENTS 1 MAXEXTENTS 121 PCTINCREASE 50) HASHKEYS HASH_K";


/****************************************************************************/
/* Création d'un INDEX sur un CLUSTER:										*/
/****************************************************************************/
char *dba19 =
"CREATE UNIQUE INDEX CLUST_INAME ON CLUSTER  CLNAME TABLESPACE SYSTEM \
 PCTFREE 10 INITRANS 2 MAXTRANS 255 \
 STORAGE ( INITIAL 10K NEXT 24K MINEXTENTS 1 MAXEXTENTS 121 PCTINCREASE 50 FREELISTS 1)";

/****************************************************************************/
/* Création d'un INDEX dans un CLUSTER avec l'option TABLE=ACESS$:			*/
/****************************************************************************/
char *dba20 =
"CREATE UNIQUE INDEX IND_CL_TABLE ON ACCESS$ TABLESPACE SYSTEM \
 PCTFREE 10 INITRANS 2 MAXTRANS 255 \
 STORAGE ( INITIAL 10K NEXT 24K MINEXTENTS 1 MAXEXTENTS 121 PCTINCREASE 50 FREELISTS 1)";

/****************************************************************************/
/* Ajout d'une Table CCOL$ dans un CLUSTER C_COBJ#							*/
/****************************************************************************/
char *dba21 =
"CREATE TABLE CCOL$ (\
   CON# NUMBER NOT NULL, \
   OBJ# NUMBER NOT NULL, \
   COL# NUMBER NOT NULL, \
   POS# NUMBER NULL, \
   INTCOL# NUMBER NOT NULL, \
   SPARE1 NUMBER NULL, \
   SPARE2 NUMBER NULL, \
   SPARE3 NUMBER NULL, \
   SPARE4 VARCHAR2(1000) NULL, \
   SPARE5 VARCHAR2(1000) NULL, \
   SPARE6 DATE NULL,  \
   CHECK (CON# IS NOT NULL),  \
   CHECK (OBJ# IS NOT NULL),  \
   CHECK (COL# IS NOT NULL),  \
   CHECK (INTCOL# IS NOT NULL))  \
 CLUSTER C_COBJ# (OBJ#) TABLESPACE SYSTEM";

/****************************************************************************/
/* Exemple de création d'un USER											*/
/****************************************************************************/
char *dba22 =
"CREATE USER USER_NAME IDENTIFIED BY PassWd \
 DEFAULT TABLESPACE SYSTEM \
 TEMPORARY TABLESPACE SYSTEM \
 PROFILE DEFAULT \
 PASSWORD EXPIRE ACCOUNT UNLOCK; \
 ;;; \
 GRANT CONNECT TO USER_NAME; \
 GRANT RESOURCE TO USER_NAME; \
 GRANT SNMPAGENT TO USER_NAME; \
 GRANT AQ_ADMINISTRATOR_ROLE TO USER_NAME; \
 GRANT CREATE PUBLIC SYNONYM TO USER_NAME;\
 GRANT UNLIMITED TABLESPACE TO USER_NAME;\
 GRANT ALTER ON HDGADM.APPORT1 TO USER_NAME;\
 GRANT DELETE ON HDGADM.APPORT1 TO USER_NAME;\
 GRANT INDEX ON HDGADM.APPORT1 TO USER_NAME;\
 GRANT INSERT ON HDGADM.APPORT1 TO USER_NAME;\
 GRANT REFERENCES ON HDGADM.APPORT1 TO USER_NAME; \
 GRANT SELECT ON HDGADM.APPORT1 TO USER_NAME; \
 GRANT UPDATE ON HDGADM.APPORT1 TO USER_NAME; \
 ALTER USER USER_NAME DEFAULT ROLE ALL";


/****************************************************************************/
/* Liste des TABLESPACE_NAME, FILE_ID et nombre de blocs					*/
/****************************************************************************/
char *dba23 =
"SELECT tablespace_name, file_id, SUM(blocks) \
      FROM sys.dba_free_space \
      GROUP BY tablespace_name, file_id \
      ORDER BY tablespace_name, file_id";


/****************************************************************************/
/* Liste des INDEXS/TABLES, TABLESPACES, OWNER, FILE_ID et nombre de blocs	*/
/* contenus dans un table space.											*/
/****************************************************************************/
char *dba24 =
"SELECT ds.segment_name, ds.segment_type, ds.tablespace_name, ds.owner,\
         f.file#, e.block#, e.length, ds.blocks, e.ext#, ds.partition_name \
      FROM sys.uet$ e, sys.sys_dba_segs ds, sys.file$ f \
      WHERE e.segfile# = ds.relative_fno \
        AND e.segblock# = ds.header_block \
        AND e.ts# = ds.tablespace_id \
        AND e.ts# = f.ts# \
        AND e.file# = f.relfile# \
        AND ds.tablespace_name = 'CLIENT' \
      ORDER BY f.file#, e.block#";

/****************************************************************************/
/* Liste des FICHIERS d'un TABLESPACES										*/
/****************************************************************************/
char *dba25 =
"SELECT file_name, file_id, tablespace_name, blocks \
      FROM sys.dba_data_files \
     ORDER BY tablespace_name, file_id";


/****************************************************************************/
/* INFOS Storage d'une Table.												*/
/****************************************************************************/
char *dba26 =  
"SELECT tablespace_name, initial_extent, next_extent, min_extents, \
         max_extents, pct_increase, freelists, freelist_groups, \
         pct_free, pct_used, ini_trans, max_trans, \
		 TO_CHAR(last_analyzed, 'DD-MON-YYYY   HH24:MI'), num_rows, sample_size, \
         empty_blocks, avg_space, chain_cnt, avg_row_len, \
         avg_space_freelist_blocks, num_freelist_blocks, partitioned, \
         DECODE(iot_type, NULL, 0, 1) \
      FROM sys.dba_tables \
      WHERE owner = 'OPS$HSTTEXP' \
       AND table_name = 'AGOBJE'";

/****************************************************************************/
/* Infos:																	*/
/* - Colonnes d'une TABLE.													*/
/* - Indexs d'une Table.													*/
/* - Colonnes d'un index.													*/
/* - Contraintes d'une table.												*/
/* - Colonnes d'une contrainte.												*/
/* VOIR REQUETES dans sttuti18.c											*/
/****************************************************************************/

/****************************************************************************/
/* INFOS Storage d'un Index.												*/
/****************************************************************************/
char *dba27 =
"SELECT tablespace_name, initial_extent, next_extent, min_extents, \
         max_extents, pct_increase, freelists, freelist_groups, \
         pct_free, ini_trans, max_trans, TO_CHAR(last_analyzed, \
         'DD-MON-YYYY   HH24:MI'), num_rows, sample_size, distinct_keys, \
         leaf_blocks, avg_leaf_blocks_per_key, avg_data_blocks_per_key, \
         clustering_factor, partitioned, owner \
      FROM sys.dba_indexes \
      WHERE table_owner = 'OPS$HSTTEXP' \
       AND index_name = 'COMPTR_CLI_ID'";


/****************************************************************************/
/* Liste des Triggers d'une TABLE.											*/
/****************************************************************************/
char *dba28 =
"SELECT trigger_name, owner || '.' || trigger_name \
    FROM sys.dba_triggers \
    WHERE table_owner LIKE 'OPS$HSTTEXP' \
      AND table_name LIKE 'COMPTR' \
    ORDER BY 1";


/****************************************************************************/
/* PLAN d'execution d'une requête.											*/
/* (ce doit être la dernière requête présente dans vmq_plan					*/
/* Il faut être DBA ou SYS.													*/
/****************************************************************************/
char *dba29 =
"SELECT /*+ FIRST_ROWS */  \
  sqlid, \
  executions, \
  operation, \
  options, \
  cardinality, \
  object_owner, \
  object_name, \
  object_type, \
  object_node, \
  other, \
  other_tag, id, parent_id, position, \
  partition_start, partition_stop, partition_id FROM \
 vmq_sql_plan_cost_all ORDER BY sqlid";


/****************************************************************************/
/* Autre requête utilisée dans les plans de tables.							*/
/****************************************************************************/
char *dba30 =
"/*VMQ*/ \
 SELECT \
 operation, options, cardinality, object_owner, object_name, \
 object_type, object_node, other, other_tag, position, id, parent_id, \
 partition_start, partition_stop, partition_id FROM plan_table WHERE statement_id = :1";


/****************************************************************************/
/* informations concernant une table (tablespace, storage...)				*/
/****************************************************************************/
char *dba31 =
"SELECT tablespace_name, initial_extent, next_extent, min_extents, \
       max_extents, pct_increase, freelists, freelist_groups, \
       pct_free, pct_used, ini_trans, max_trans, \
	   TO_CHAR(last_analyzed, 'DD-MON-YYYY   HH24:MI'), num_rows, sample_size, \
       empty_blocks, avg_space, chain_cnt, avg_row_len, \
       avg_space_freelist_blocks, num_freelist_blocks, partitioned, \
       DECODE(iot_type, NULL, 0, 1) \
    FROM sys.dba_tables \
    WHERE owner = 'OPS$HSTTEXP' \
      AND table_name = 'AGOBJE'";

/****************************************************************************/
/* infos générales concernant le tablespace CLIENT.							*/
/****************************************************************************/
char *dba32 =
"SELECT fe.ts#, fs.file_id, fe.block#, fe.length \
    FROM sys.dba_free_space fs, sys.fet$ fe, sys.ts$ ts \
    WHERE ts.ts# = fe.ts# \
      AND fs.tablespace_name = ts.name \
      AND fs.relative_fno = fe.file# \
      AND fs.block_id = fe.block# \
      AND ts.name = 'CLIENT' \
    ORDER BY ts#, file_id, block#";


/****************************************************************************/
/* Selectionner curseurs (ouverts/courrants) de la cession SQL de SID n°20.	*/
/****************************************************************************/
char *dba33 =
"SELECT /*+ INDEX (c) INDEX (q) USE_NL (q) */ \
        q.piece, q.sql_text \
     FROM v$open_cursor c, v$sqltext_with_newlines q \
     WHERE c.sid = 20 \
       AND c.address = q.address \
       AND c.hash_value = q.hash_value \
     ORDER BY q.address, q.hash_value, q.piece";





/****************************************************************************/
/* Selectionner la liste des TABLESPACES.									*/
/****************************************************************************/
char *dba34 =
"SELECT ts.ts#, dbats.tablespace_name \
    FROM sys.ts$ ts, sys.dba_tablespaces dbats \
    WHERE status != 'INVALID' \
      AND ts.name = dbats.tablespace_name \
    ORDER BY dbats.tablespace_name";

/****************************************************************************/
/* même chose que précédement avec d'autres infos sur le STORAGE des TBSP.	*/
/****************************************************************************/
char *dba35 =
"SELECT tablespace_name, initial_extent / 1024, next_extent / 1024, \
         min_extents, max_extents, pct_increase \
      FROM sys.dba_tablespaces \
      WHERE status != 'INVALID' \
      ORDER BY tablespace_name";


/****************************************************************************/
/* Selection des TABLESPACES et FICHIERS associés.							*/
/****************************************************************************/
char *dba36 =
"SELECT file_name, file_id, tablespace_name, blocks \
      FROM sys.dba_data_files \
  ORDER BY tablespace_name, file_id";


/****************************************************************************/
/* Liste des TBSP avec leurs Blocs Libres...								*/
/****************************************************************************/
char *dba37 =
"SELECT tablespace_name, file_id, SUM(blocks) \
 FROM sys.dba_free_space \
 GROUP BY tablespace_name, file_id \
 ORDER BY tablespace_name, file_id";

/****************************************************************************/
/* Texte SQL d'une requête lorsque l'on a l'adresse et la HVALUES.			*/
/****************************************************************************/
char *dba38 =
"SELECT /*+ INDEX (q) */ \
       q.piece, q.sql_text \
    FROM v$sqltext_with_newlines q \
    WHERE q.address = :1 \
      AND q.hash_value = :2";

/****************************************************************************/
/* Informations sur les CESSIONS.											*/
/****************************************************************************/
char *dba39 =
"SELECT * \
    FROM v$session \
    WHERE sid IN (:1, :2, :3, :4, :5, :6, :7, :8, :9, :10)";


/****************************************************************************/
/* informations sur les TABLES et INDEXS du tablespace.						*/
/****************************************************************************/
char *dba40 =
"SELECT ds.segment_name, ds.segment_type, ds.tablespace_name, ds.owner, \
         f.file#, e.block#, e.length, ds.blocks, e.ext#, ds.partition_name \
      FROM sys.uet$ e, sys.sys_dba_segs ds, sys.file$ f \
      WHERE e.segfile# = ds.relative_fno \
        AND e.segblock# = ds.header_block \
        AND e.ts# = ds.tablespace_id \
        AND e.ts# = f.ts# \
        AND e.file# = f.relfile# \
        AND ds.tablespace_name = 'CLIENT' \
      ORDER BY f.file#, e.block#";


/****************************************************************************/
/* ANALYZE de TABLES et REQUETES.											*/
/****************************************************************************/
char *dba41 ="ANALYZE TABLE entr_cli_compt COMPUTE STATISTICS ";
char *dba42 ="ANALYZE TABLE entr_cli_compt COMPUTE STATISTICS FOR ALL INDEXES ";
char *dba43 =
"EXPLAIN PLAN \
 SET STATEMENT_ID = 'toto' FOR \
 SELECT count(*), a.codguori, sum(b.mntbours) from comptr a, encour b where \
 a.codbanqu=b.codbanqu AND a.numcompt=b.numcompt AND a.codguori=b.codguori \
 group by a.codguori";
char *dbab =
"SELECT operation, options, object_name, id, parent_id, position  FROM plan_table \
 WHERE statement_id = 'toto' ORDER BY id ";

char *dba44 =
"CREATE VIEW test AS SELECT id, parent_id, \
 SUBSTR(lpad(' ', 2*(level-1))||operation||' '||options||' '||object_name||' '|| \
 decode(id, 0, 'Cost = '||position), 1, 80) \"Query Plan\"FROM plan_table \
 START WITH id = 0 and statement_id = 'toto' \
 CONNECT BY prior id = parent_id and statement_id = 'toto'";

/* Ex: la requête ci-dessus donne:											*/
/* Rem: Le substr(..,1,80) est pour limiter la longueur affichée.			*/
/* Rem: il faut avoir passé la requête dbaa avant pour que plan_table		*/
/* Rem: on peut ajouter la colonne cardinality de plan_table pour avoir le	*/
/*      nombre de lignes de la table (ou de la sous requête à ce niveau du	*/
/*      plan d'exécution.													*/
/*      soit rempli!!!														*/
/*       ID PARENT_ID Query Plan
--------- --------- --------------------------------------------------------------------------------
        0           SELECT STATEMENT   Cost = 1166724
        1         0   SORT GROUP BY
        2         1     MERGE JOIN
        3         2       SORT JOIN
        4         3         TABLE ACCESS FULL ENCOUR
        5         2       SORT JOIN
        6         5         TABLE ACCESS FULL COMPTR

7 rows selected.  */

char *dba45 ="SELECT * FROM TEST ORDER BY id, parent_id";
