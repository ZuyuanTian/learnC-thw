#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>


struct Address {
    int id;
    int set;
    char *name;
    char *email;
    short age;
};

struct Database {
    int max_rows;
    int max_data;
    struct Address *rows;
};

struct Connection {
    FILE *file;
    struct Database *db;
};

static struct Connection *conn;

void Address_print(struct Address *addr)
{
    printf("id:%d age:%d name:%s email:%s\n",
            addr->id, addr->age, addr->name,  addr->email);
}
void Database_close()
{
    if(conn) {
        if(conn->file) fclose(conn->file);
        if(conn->db) {
            if(conn->db->rows) {
                for(int i = 0; i < conn->db->max_rows; i++) {
                    free(conn->db->rows[i].name);
                    free(conn->db->rows[i].email);
                }
            free(conn->db->rows);
            }
        free(conn->db);
        }
    free(conn);
    }
}

void die(const char *message)
{
    if(errno) {
        perror(message);
    } else {
        printf("ERROR: %s\n", message);
    }
    Database_close();
    exit(1);
}

struct Database *Database_malloc(int max_rows, int max_data)
{
    struct Database *new_db = malloc(sizeof(struct Database));
    if (!new_db) die("Memory error");
    new_db->max_rows = max_rows;
    new_db->max_data = max_data;
    new_db->rows = malloc(sizeof(struct Address)*max_rows);
    if(!new_db->rows) die("Memory error");
    for(int i = 0; i < max_rows; i++) {
        new_db->rows[i].name = malloc(sizeof(char)*max_data);
        if(!new_db->rows[i].name) die("Memory error");
        new_db->rows[i].email = malloc(sizeof(char)*max_data);
        if(!new_db->rows[i].email) die("Memory error");
    }
    
    return new_db;
}

void Database_load(void)
{
    int max_rows;
    int max_data;
    
    int rc = fread(&(max_rows), sizeof(max_rows), 1, conn->file);
    if(rc != 1) die("Failed to load database.");
    rc = fread(&(max_data), sizeof(max_data), 1, conn->file);
    if(rc != 1) die("Failed to load database.");
    
    conn -> db = Database_malloc(max_rows, max_data);
    struct Database *db = conn->db;

    db->max_rows = max_rows;
    db->max_data = max_data;
    for(int i = 0; i < max_rows; i++) {
        rc = fread(&(db->rows[i].id), sizeof(db->rows[i].id), 1, conn->file);
        if(rc != 1) die("Failed to load row.i.");
        
        rc = fread(&(db->rows[i].set), sizeof(db->rows[i].set), 1, conn->file);
        if(rc != 1) die("Failed to load row.set.");

        rc = fread(&(db->rows[i].age), sizeof(db->rows[i].age), 1, conn->file);
        if(rc != 1) die("Failed to load row.age.");
        
        rc = fread(db->rows[i].name, sizeof(char), max_data, conn->file);
        if(rc != max_data) die("Failed to load row.name.");
        
        rc = fread(db->rows[i].email, sizeof(char), max_data, conn->file);
        if(rc != max_data) die("Failed to load row.email.");
    }
}

struct Connection *Database_open(const char *filename, char mode, int argc)
{
    conn = calloc(1, sizeof(struct Connection));
    if(!conn) die("Memory error");

    if(mode == 'c') {
        if(argc != 5) die("please specify the max_rows and max_data");
        conn->file = fopen(filename, "w");
    } else {
        conn->file = fopen(filename, "r+");

        if(conn->file) {
            Database_load();
        }
    }

    if(!conn->file) die("Failed to open the file");

    return conn;
}

void Database_write(void)
{
    rewind(conn->file);
    struct Database *db = conn->db;
    FILE *file = conn->file;

    int rc = fwrite(&(db -> max_rows), sizeof(db -> max_rows), 1, file);
    if(rc != 1) die("Fail to write max_rows.");
    rc = fwrite(&(db -> max_data), sizeof(db -> max_data), 1, file);
    if(rc != 1) die("Fail to write max_data.");
     
    for(int i = 0; i < db -> max_rows; i++)
    {
        struct Address *row = (db -> rows) + i;
        rc = fwrite(&(row -> id), sizeof(row -> id), 1, file);
        if(rc != 1) die("Fail ot write id.");
        
        rc = fwrite(&(row -> set), sizeof(row -> set), 1, file);
        if(rc != 1) die("Fail ot write set.");

        rc = fwrite(&(row -> age), sizeof(row -> age), 1, file);
        if(rc != 1) die("Fail ot write age.");

        rc = fwrite(row -> name, sizeof(char), db -> max_data, file);
        if(rc != db -> max_data) die("Fail ot write name.");

        rc = fwrite(row -> email, sizeof(char), db -> max_data, file);
        if(rc != db -> max_data) die("Fail ot write email.");
    } 
    
    rc = fflush(conn->file);
    if(rc == -1) die("Cannot flush database.");
}

void Database_create(void)
{
    int i = 0;
    int max_rows = conn->db->max_rows;

    for(i = 0; i < max_rows; i++) {
        // address struct is allocated in Database_malloc, so here we just need to set the id and set flag
        conn->db->rows[i].id = i;
        conn->db->rows[i].set = 0;
        conn->db->rows[i].age = 0;
    }
}

void Database_set(int id, short age, const char *name, const char *email)
{
    struct Address *addr = &conn->db->rows[id];
    if(addr->set) die("Already set, delete it first");
    int max_data = conn->db->max_data;
    
    addr->set = 1;
    addr->age = age;
    // WARNING: bug, read the "How To Break It" and fix this
    // char *res = strncpy(addr->name, name, MAX_DATA);
    char *res = strncpy(addr->name, name, max_data-1);
    *(addr->name+max_data-1) = '\0';
    // demonstrate the strncpy bug
    if(!res) die("Name copy failed");

    res = strncpy(addr->email, email, max_data-1);
    *(addr->email+max_data-1) = '\0';
    if(!res) die("Email copy failed");
}

void Database_get(int id)
{
    struct Address *addr = &conn->db->rows[id];

    if(addr->set) {
        Address_print(addr);
    } else {
        die("ID is not set");
    }
}

void Database_delete(struct Connection *conn, int id)
{
    conn->db->rows[id].id = id;
    conn->db->rows[id].set = 0;
}

void Database_list(void)
{
    int i = 0;
    struct Database *db = conn->db;
    int max_rows = db->max_rows;
    for(i = 0; i < max_rows; i++) {
        struct Address *cur = &db->rows[i];

        if(cur->set) {
            Address_print(cur);
        }
    }
}

int Database_find_name(const char *name, int *res_list)
{
    int i = 0;
    int j = 0;
    
    struct Database *db = conn->db;
    int max_rows = db->max_rows;
    for(i = 0, j = 0; i < max_rows; i++) {
        struct Address *cur = &db->rows[i];

        if(cur->set && strcmp(cur->name, name) == 0) {
            res_list[j] = cur->id;
            j++;
        }
    }
    if(j == 0) return -1;
    else return 0;
}

int Database_find_age(short age, int *res_list)
{
    int i = 0;
    int j = 0;
    struct Database *db = conn->db;
    int max_rows = db->max_rows;
    for(i = 0; i < max_rows; i++) {
        struct Address *cur = &db->rows[i];

        if(cur->set && cur -> age == age) {
            res_list[j] = cur->id;
            j++;
        }    
    }
    
    if(j == 0) return -1;
    else return 0;
}

int main(int argc, char *argv[])
{
    if(argc < 3) die("USAGE: ex17 <dbfile> <action> [action params]");
    int id;
    int max_rows;
    int max_data;
    char *filename = argv[1];
    char action = argv[2][0];
    
    conn = Database_open(filename,action,argc); 
    //here db -> rows is a wild pointer, malloc it with database_malloc/load

    switch(action) {
        case 'c':
            if(argc == 5){
                max_rows = atoi(argv[3]); 
                max_data = atoi(argv[4]);
            } else
                die("please specify the max_rows and max_data");
            conn -> db = Database_malloc(max_rows, max_data);
            printf("max_rows: %d, max_data: %d\n", conn->db->max_rows, conn->db->max_data);
            Database_create();
            //printf("Database created.\n");
            Database_write();
            //printf("Database written.\n");
            break;

        case 'f':
            if(argc != 4) die("Need a name or age to find");
            max_rows = conn->db->max_rows;
            int *res_list = malloc(sizeof(int)*max_rows);
            if(!res_list) die("Memory error");
            for(int i = 0; i < conn->db->max_rows; i++) {
                res_list[i] = -1;
            }
            if((argv[3][0] > 'A' && argv[3][0] < 'Z') || (argv[3][0] > 'a' && argv[3][0] < 'z')) {
                Database_find_name(argv[3], res_list);

            }
            if((argv[3][0] > '0' && argv[3][0] < '9')) {
                Database_find_age(atoi(argv[3]), res_list);
            }
            
            if(res_list[0] == -1) {
                printf("Not found.\n");
            } else {
                printf("Found:\n");
                int i = 0;
                while(i < max_rows && res_list[i] != -1 ) 
                { 
                    Database_get(res_list[i]);
                    i++;
                }    
            }
            free(res_list);
            break;

        case 'g':
            id = atoi(argv[3]);
            max_rows = conn->db->max_rows;
            if(id >= max_rows) die("There's not that many records.");
            if(argc != 4) die("Need an id to get");      
            Database_get(id);
            break;

        case 's':
            id = atoi(argv[3]);
            max_rows = conn->db->max_rows;
            if(id >= max_rows) die("There's not that many records.");
            if(argc != 7) die("Need id, age, name, email to set.");
            Database_set(id, atoi(argv[4]), argv[5], argv[6]);
            Database_write();
            break;

        case 'd':
            id = atoi(argv[3]);
            max_rows = conn->db->max_rows;
            if(id >= max_rows) die("There's not that many records.");
            if(argc != 4) die("Need id to delete");
            Database_delete(conn, id);
            Database_write();
            break;

        case 'l':
            Database_list();
            break;
        default:
            die("Invalid action, only: c=create, g=get, s=set, d=del, l=list");
    }

    Database_close();

    return 0;
}
