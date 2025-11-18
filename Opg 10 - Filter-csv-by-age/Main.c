// --- MAIN FUNCTION ---

#include <stdio.h>
#include <stdlib.h>
#include "CSV.c"  // Inkluder CSV filtrerings funktioner

int main(int argc, char *argv[]) {  // Hovedfunktion der modtager kommandolinje argumenter
    // Parse command line arguments
    if (argc != 4) {                // Hvis ikke nøjagtigt 4 argumenter (program, input, output, max_age)
        fprintf(stderr, "Usage: %s <input_file> <output_file> <max_age>\n", argv[0]);  // Print usage besked
        return 1;                   // Afslut med fejlkode
    }
    
    ifile = argv[1];                // Sæt input filnavn fra første argument
    ofile = argv[2];                // Sæt output filnavn fra andet argument
    filter_age_max = atoi(argv[3]); // Konverter tredje argument til integer for max alder
    
    // Open input file
    FILE *input = fopen(ifile, "r"); // Åbn input fil i læse-mode
    if (!input) {                   // Hvis filen ikke kan åbnes
        perror("Error opening input file"); // Print system fejlbesked
        return 1;                   // Afslut med fejlkode
    }
    
    // Open output file
    FILE *output = fopen(ofile, "w"); // Åbn output fil i skrive-mode
    if (!output) {                  // Hvis filen ikke kan åbnes
        perror("Error opening output file"); // Print system fejlbesked
        fclose(input);              // Luk input filen først
        return 1;                   // Afslut med fejlkode
    }
    
    // Filter the CSV
    filter_csv(input, output);      // Kald filter funktionen med åbne filer
    
    // Close files
    fclose(input);                  // Luk input filen
    fclose(output);                 // Luk output filen
    
    printf("Filtering completed. Results written to %s\n", ofile); // Print success besked
    return 0;                       // Afslut med success kode
}