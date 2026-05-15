#include <stdio.h> 
#include <string.h>

int main() { 
    char fn[50], old_s[50], new_s[50]; 
    int count = 0; 

    FILE *fptr, *temp; 
    
    printf("Enter filename: "); 
    scanf("%49s", fn); 

    printf("Enter string to replace: "); 
    scanf("%49s", old_s); 

    printf("Enter new string: "); 
    scanf("%49s", new_s); 

    fptr = fopen(fn, "r"); 
    temp = fopen("temp.txt", "w"); 

    if (fptr == NULL || temp == NULL) {
        printf("Error opening files.\n");
        if (fptr) fclose(fptr);
        if (temp) fclose(temp);
        return 1; 
    }

    int old_len = strlen(old_s);
    int ch;

    while ((ch = fgetc(fptr)) != EOF) {
        // Check if the current character matches the start of old_s
        if (ch == old_s[0]) {
            long pos = ftell(fptr) - 1; // Save current file position
            int match = 1;

            // Check subsequent characters
            for (int i = 1; i < old_len; i++) {
                int next_ch = fgetc(fptr);
                if (next_ch != old_s[i]) {
                    match = 0;
                    break;
                }
            }

            if (match) {
                // Found a complete match: write new string
                fprintf(temp, "%s", new_s);
                count++;
            } else {
                // Match failed: reset file pointer and print original character
                fseek(fptr, pos, SEEK_SET);
                fputc(fgetc(fptr), temp);
            }
        } else {
            fputc(ch, temp);
        }
    }

    fclose(fptr); 
    fclose(temp); 
    
    remove(fn); 
    rename("temp.txt", fn); 

    printf("Total appearances replaced: %d\n", count); 
    return 0;
}
