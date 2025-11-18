#include <stdio.h>          // Standard input/output funktioner (printf, fgets, fprintf, etc.)
#include <stdlib.h>         // Standard library funktioner (malloc, free, strtoul, etc.)
#include <string.h>         // String manipulation funktioner (strlen, strtok, strcspn)
#include <errno.h>          // Error number definitions for system calls

#define LINE_MAX 100        // Definerer maksimum længde af en linje til 100 karakterer
#define CSV_DELIM ","       // Definerer komma som delimiter for CSV-opdeling

unsigned filter_age_max = 0;   // Global variabel der holder maksimal alder for filtrering
char *ifile = NULL, *ofile = NULL;  // Globale pointere til input- og output-filnavne

// --- CSV FILTERING FUNCTIONS ---
void filter_csv(FILE *istream, FILE *ostream) {  // Funktion der filtrerer CSV-data fra input til output
    char line[LINE_MAX];    // Buffer array til at holde hver linje (max 100 chars)
    size_t line_no = 0;     // Tæller for linjenummer (starter på 0)

    while (fgets(line, LINE_MAX, istream)) {  // Læser linje for linje fra input stream indtil EOF
        line_no++;          // Incrementer linjenummer for hver læst linje

        // Skip empty lines
        if (strlen(line) <= 1) {              // Hvis linjen kun indeholder newline eller er tom (length <= 1)
            fprintf(stderr, "Warning: empty line at %zu\n", line_no);  // Print warning til stderr med linjenummer
            continue;       // Spring til næste iteration af loop (skip denne linje)
        }

        // Remove trailing newline
        line[strcspn(line, "\n")] = '\0';     // Find position af newline og erstat med null-terminator for at fjerne \n

        // Split line into name and age
        char *name = strtok(line, CSV_DELIM); // Få første token (navn) ved at splitte på komma
        char *age_str = strtok(NULL, CSV_DELIM);  // Få næste token (alder som string) fra samme linje

        if (!name || !age_str) {              // Hvis enten navn eller alder mangler (NULL pointer)
            fprintf(stderr, "Warning: invalid CSV format at line %zu\n", line_no);  // Print fejlbesked til stderr
            continue;       // Spring til næste linje
        }

        // Convert age string to integer
        char *endptr;       // Pointer til at checke om hele strengen blev konverteret
        unsigned age = strtoul(age_str, &endptr, 10);  // Konverter alder-string til unsigned long (base 10)
        
        if (*endptr != '\0') {                // Hvis der er karakterer tilbage efter konvertering
            fprintf(stderr, "Warning: invalid age format at line %zu\n", line_no);  // Print fejlbesked
            continue;       // Spring til næste linje
        }

        // Filter by age
        if (age <= filter_age_max) {          // Hvis alderen er mindre end eller lig med max-filter
            fprintf(ostream, "%s,%u\n", name, age);  // Skriv navn og alder til output stream
        }
    }
}