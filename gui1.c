#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "raylib.h"
#include "planner.h" // Include the shared header

// Define RAYGUI_IMPLEMENTATION before including raygui.h
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define SCREEN_WIDTH 900
#define SCREEN_HEIGHT 600

// GUI-specific variables
int currentPage = 0;
int selectedSeance = -1;
bool showAddPanel = false;
bool showEditPanel = false;
bool showDeleteConfirm = false;
bool showSearchPanel = false;
char searchTerm[50] = {0};
bool searchByDate = false;
int searchResults[MAX_SEANCES];
int numSearchResults = 0;
int activeTextBox = 0; // 0 = none, 1 = matiere, 2 = date, 3 = duree, 4 = priorite
bool editMode = false;

// Temporary variables for adding/editing
char tempMatiere[50] = {0};
char tempDate[12] = {0};
char tempDuree[10] = {0};
char tempPriorite[10] = {0};
bool sortByPriority = false;
bool sortByDate = false;

// Function prototypes
void DrawMainMenu(void);
void DrawAddPanel(void);
void DrawEditPanel(void);
void DrawDeleteConfirm(void);
void DrawSearchPanel(void);
void DrawSessionList(void);
void SearchSessions(void);
void ResetActiveTextBox(void);

// Main function
int guiMain(void) {
    // Initialize window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Planificateur de Révisions");
    SetTargetFPS(60);
    
    // Load planning from file if exists
    chargerPlanning();
    
    // Set GUI style
    GuiSetStyle(DEFAULT, TEXT_SIZE, 16);
    GuiSetStyle(DEFAULT, TEXT_SPACING, 2);
    
    // Main game loop
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        // Draw interface based on current state
        DrawMainMenu();
        DrawSessionList();
        
        if (showAddPanel) DrawAddPanel();
        if (showEditPanel) DrawEditPanel();
        if (showDeleteConfirm) DrawDeleteConfirm();
        if (showSearchPanel) DrawSearchPanel();
        
        ResetActiveTextBox();
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}

// Draw the main menu
void DrawMainMenu(void) {
    // Title
    DrawText("Planificateur de Révisions", 20, 20, 24, DARKGRAY);
    
    // Menu buttons
    if (GuiButton((Rectangle){20, 60, 180, 30}, "Ajouter une séance")) {
        showAddPanel = true;
        memset(tempMatiere, 0, sizeof(tempMatiere));
        memset(tempDate, 0, sizeof(tempDate));
        memset(tempDuree, 0, sizeof(tempDuree));
        memset(tempPriorite, 0, sizeof(tempPriorite));
    }
    
    if (GuiButton((Rectangle){20, 100, 180, 30}, "Modifier une séance")) {
        if (selectedSeance >= 0 && selectedSeance < nbSeances) {
            showEditPanel = true;
            strcpy(tempMatiere, planning[selectedSeance].matiere);
            strcpy(tempDate, planning[selectedSeance].date);
            sprintf(tempDuree, "%d", planning[selectedSeance].duree);
            sprintf(tempPriorite, "%d", planning[selectedSeance].priorite);
        }
    }
    
    if (GuiButton((Rectangle){20, 140, 180, 30}, "Supprimer une séance")) {
        if (selectedSeance >= 0 && selectedSeance < nbSeances) {
            showDeleteConfirm = true;
        }
    }
    
    if (GuiButton((Rectangle){20, 180, 180, 30}, "Rechercher")) {
        showSearchPanel = true;
        memset(searchTerm, 0, sizeof(searchTerm));
        searchByDate = false;
        numSearchResults = 0;
    }
    
    if (GuiButton((Rectangle){20, 220, 180, 30}, "Trier par priorité")) {
        sortByPriority = true;
        sortByDate = false;
        trierParPriorite();
    }
    
    if (GuiButton((Rectangle){20, 260, 180, 30}, "Trier par date")) {
        sortByDate = true;
        sortByPriority = false;
        trierParDate();
    }
    
    if (GuiButton((Rectangle){20, 300, 180, 30}, "Sauvegarder")) {
        sauvegarderPlanning();
    }
    
    if (GuiButton((Rectangle){20, 340, 180, 30}, "Charger")) {
        chargerPlanning();
    }
    
    // Status bar
    char statusText[100];
    sprintf(statusText, "Nombre de séances: %d", nbSeances);
    DrawText(statusText, 20, SCREEN_HEIGHT - 30, 16, DARKGRAY);
}

// Draw the session list
void DrawSessionList(void) {
    Rectangle listArea = {220, 60, SCREEN_WIDTH - 240, SCREEN_HEIGHT - 80};
    DrawRectangleRec(listArea, LIGHTGRAY);
    
    // Header
    DrawRectangle(220, 60, SCREEN_WIDTH - 240, 30, DARKGRAY);
    DrawText("Matière", 230, 65, 16, RAYWHITE);
    DrawText("Date", 430, 65, 16, RAYWHITE);
    DrawText("Durée", 530, 65, 16, RAYWHITE);
    DrawText("Priorité", 630, 65, 16, RAYWHITE);
    
    // List items
    int itemsPerPage = 15;
    int startIdx = currentPage * itemsPerPage;
    int endIdx = startIdx + itemsPerPage;
    if (endIdx > nbSeances) endIdx = nbSeances;
    
    for (int i = startIdx; i < endIdx; i++) {
        int y = 95 + (i - startIdx) * 30;
        Rectangle itemRect = {220, y, SCREEN_WIDTH - 240, 30};
        
        // Highlight selected item
        if (i == selectedSeance) {
            DrawRectangleRec(itemRect, SKYBLUE);
        }
        
        // Handle click on item
        if (CheckCollisionPointRec(GetMousePosition(), itemRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedSeance = i;
        }
        
        // Color based on priority
        Color priorityColor = DARKGRAY;
        switch (planning[i].priorite) {
            case 1: priorityColor = DARKGREEN; break;
            case 2: priorityColor = GREEN; break;
            case 3: priorityColor = YELLOW; break;
            case 4: priorityColor = ORANGE; break;
            case 5: priorityColor = RED; break;
        }
        
        // Draw item data
        DrawText(planning[i].matiere, 230, y + 5, 16, BLACK);
        DrawText(planning[i].date, 430, y + 5, 16, BLACK);
        
        char dureeStr[20];
        sprintf(dureeStr, "%d min", planning[i].duree);
        DrawText(dureeStr, 530, y + 5, 16, BLACK);
        
        char prioriteStr[5];
        sprintf(prioriteStr, "%d", planning[i].priorite);
        DrawText(prioriteStr, 630, y + 5, 16, priorityColor);
    }
    
    // Pagination controls
    if (nbSeances > itemsPerPage) {
        if (GuiButton((Rectangle){SCREEN_WIDTH - 180, SCREEN_HEIGHT - 40, 80, 30}, "Précédent") && currentPage > 0) {
            currentPage--;
        }
        
        if (GuiButton((Rectangle){SCREEN_WIDTH - 90, SCREEN_HEIGHT - 40, 80, 30}, "Suivant") && (currentPage + 1) * itemsPerPage < nbSeances) {
            currentPage++;
        }
        
        char pageInfo[20];
        sprintf(pageInfo, "Page %d/%d", currentPage + 1, (nbSeances + itemsPerPage - 1) / itemsPerPage);
        DrawText(pageInfo, SCREEN_WIDTH - 200, SCREEN_HEIGHT - 40, 16, DARKGRAY);
    }
}

// Draw the add session panel
void DrawAddPanel(void) {
    int panelWidth = 400;
    int panelHeight = 300;
    int x = (SCREEN_WIDTH - panelWidth) / 2;
    int y = (SCREEN_HEIGHT - panelHeight) / 2;
    
    // Panel background
    DrawRectangle(x, y, panelWidth, panelHeight, ColorAlpha(RAYWHITE, 0.9f));
    DrawRectangleLines(x, y, panelWidth, panelHeight, DARKGRAY);
    DrawText("Ajouter une séance", x + 20, y + 20, 20, DARKGRAY);
    
    // Define rectangles for text boxes
    Rectangle matiereRect = (Rectangle){x + 130, y + 60, 250, 25};
    Rectangle dateRect = (Rectangle){x + 130, y + 95, 250, 25};
    Rectangle dureeRect = (Rectangle){x + 130, y + 130, 250, 25};
    Rectangle prioriteRect = (Rectangle){x + 130, y + 165, 250, 25};
    
    // Input fields
    GuiLabel((Rectangle){x + 20, y + 60, 100, 25}, "Matière:");
    if (GuiTextBox(matiereRect, tempMatiere, 49, (activeTextBox == 1))) {
        activeTextBox = 1;
    }
    
    GuiLabel((Rectangle){x + 20, y + 95, 100, 25}, "Date (JJ/MM/AAAA):");
    if (GuiTextBox(dateRect, tempDate, 11, (activeTextBox == 2))) {
        activeTextBox = 2;
    }
    
    GuiLabel((Rectangle){x + 20, y + 130, 100, 25}, "Durée (minutes):");
    if (GuiTextBox(dureeRect, tempDuree, 9, (activeTextBox == 3))) {
        activeTextBox = 3;
    }
    
    GuiLabel((Rectangle){x + 20, y + 165, 100, 25}, "Priorité (1-5):");
    if (GuiTextBox(prioriteRect, tempPriorite, 9, (activeTextBox == 4))) {
        activeTextBox = 4;
    }
    
    // Check for mouse clicks to set focus
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        
        if (CheckCollisionPointRec(mousePos, matiereRect)) activeTextBox = 1;
        else if (CheckCollisionPointRec(mousePos, dateRect)) activeTextBox = 2;
        else if (CheckCollisionPointRec(mousePos, dureeRect)) activeTextBox = 3;
        else if (CheckCollisionPointRec(mousePos, prioriteRect)) activeTextBox = 4;
        else activeTextBox = 0; // Click outside any textbox
    }
    
    // Handle keyboard input for the active textbox
    if (activeTextBox > 0) {
        int key = GetCharPressed();
        while (key > 0) {
            // Handle text input based on active textbox
            char *targetText;
            int maxLength;
            
            switch (activeTextBox) {
                case 1: targetText = tempMatiere; maxLength = 48; break;
                case 2: targetText = tempDate; maxLength = 11; break;
                case 3: targetText = tempDuree; maxLength = 8; break;
                case 4: targetText = tempPriorite; maxLength = 8; break;
                default: targetText = NULL; maxLength = 0; break;
            }
            
            if (targetText != NULL) {
                int textLen = strlen(targetText);
                
                // Only add the character if it doesn't exceed the buffer size
                if ((textLen < maxLength) && (key >= 32) && (key <= 125)) {
                    targetText[textLen] = (char)key;
                    targetText[textLen + 1] = '\0';
                }
            }
            
            key = GetCharPressed(); // Check for more characters
        }
        
        // Handle special keys (backspace)
        if (IsKeyPressed(KEY_BACKSPACE)) {
            char *targetText;
            
            switch (activeTextBox) {
                case 1: targetText = tempMatiere; break;
                case 2: targetText = tempDate; break;
                case 3: targetText = tempDuree; break;
                case 4: targetText = tempPriorite; break;
                default: targetText = NULL; break;
            }
            
            if (targetText != NULL) {
                int textLen = strlen(targetText);
                
                if (textLen > 0) {
                    targetText[textLen - 1] = '\0';
                }
            }
        }
        
        // Tab key to move between fields
        if (IsKeyPressed(KEY_TAB)) {
            activeTextBox = (activeTextBox % 4) + 1; // Cycle through 1-4
        }
    }
    
    // Buttons
    if (GuiButton((Rectangle){x + 130, y + 210, 100, 30}, "Ajouter")) {
        // Validate inputs
        if (strlen(tempMatiere) > 0 && strlen(tempDate) > 0 && 
            strlen(tempDuree) > 0 && strlen(tempPriorite) > 0) {
            
            int jour, mois, annee;
            if (sscanf(tempDate, "%2d/%2d/%4d", &jour, &mois, &annee) != 3 || annee < 1000) {
                printf("Format de date invalide. Veuillez entrer une date au format JJ/MM/AAAA.\n");
                return;
            }

            // Additional validation for day and month
            if (mois < 1 || mois > 12 || jour < 1 || jour > 31) {
                printf("Date invalide. Assurez-vous que le jour et le mois sont corrects.\n");
                return;
            }

            // Check for valid days in each month
            int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0)) {
                daysInMonth[1] = 29; // Leap year adjustment for February
            }
            if (jour > daysInMonth[mois - 1]) {
                printf("Date invalide. Le jour dépasse le nombre de jours dans le mois.\n");
                return;
            }
            
            int duree = atoi(tempDuree);
            int priorite = atoi(tempPriorite);
            
            // Basic validation
            if (duree > 0 && priorite >= 1 && priorite <= 5) {
                ajouterSeance(tempMatiere, tempDate, duree, priorite);
                showAddPanel = false;
                activeTextBox = 0; // Reset active textbox
            }
        }
    }
    
    if (GuiButton((Rectangle){x + 240, y + 210, 100, 30}, "Annuler")) {
        showAddPanel = false;
        activeTextBox = 0; // Reset active textbox
    }
}

// Draw the edit session panel
void DrawEditPanel(void) {
    int panelWidth = 400;
    int panelHeight = 300;
    int x = (SCREEN_WIDTH - panelWidth) / 2;
    int y = (SCREEN_HEIGHT - panelHeight) / 2;
    
    // Panel background
    DrawRectangle(x, y, panelWidth, panelHeight, ColorAlpha(RAYWHITE, 0.9f));
    DrawRectangleLines(x, y, panelWidth, panelHeight, DARKGRAY);
    DrawText("Modifier une séance", x + 20, y + 20, 20, DARKGRAY);
    
    // Define rectangles for text boxes
    Rectangle matiereRect = (Rectangle){x + 130, y + 60, 250, 25};
    Rectangle dateRect = (Rectangle){x + 130, y + 95, 250, 25};
    Rectangle dureeRect = (Rectangle){x + 130, y + 130, 250, 25};
    Rectangle prioriteRect = (Rectangle){x + 130, y + 165, 250, 25};
    
    // Input fields
    GuiLabel((Rectangle){x + 20, y + 60, 100, 25}, "Matière:");
    if (GuiTextBox(matiereRect, tempMatiere, 49, (activeTextBox == 1))) {
        activeTextBox = 1;
    }
    
    GuiLabel((Rectangle){x + 20, y + 95, 100, 25}, "Date (JJ/MM/AAAA):");
    if (GuiTextBox(dateRect, tempDate, 11, (activeTextBox == 2))) {
        activeTextBox = 2;
    }
    
    GuiLabel((Rectangle){x + 20, y + 130, 100, 25}, "Durée (minutes):");
    if (GuiTextBox(dureeRect, tempDuree, 9, (activeTextBox == 3))) {
        activeTextBox = 3;
    }
    
    GuiLabel((Rectangle){x + 20, y + 165, 100, 25}, "Priorité (1-5):");
    if (GuiTextBox(prioriteRect, tempPriorite, 9, (activeTextBox == 4))) {
        activeTextBox = 4;
    }
    
    // Check for mouse clicks to set focus
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        
        if (CheckCollisionPointRec(mousePos, matiereRect)) activeTextBox = 1;
        else if (CheckCollisionPointRec(mousePos, dateRect)) activeTextBox = 2;
        else if (CheckCollisionPointRec(mousePos, dureeRect)) activeTextBox = 3;
        else if (CheckCollisionPointRec(mousePos, prioriteRect)) activeTextBox = 4;
        else activeTextBox = 0; // Click outside any textbox
    }
    
    // Handle keyboard input for the active textbox
    if (activeTextBox > 0) {
        int key = GetCharPressed();
        while (key > 0) {
            // Handle text input based on active textbox
            char *targetText;
            int maxLength;
            
            switch (activeTextBox) {
                case 1: targetText = tempMatiere; maxLength = 48; break;
                case 2: targetText = tempDate; maxLength = 11; break;
                case 3: targetText = tempDuree; maxLength = 8; break;
                case 4: targetText = tempPriorite; maxLength = 8; break;
                default: targetText = NULL; maxLength = 0; break;
            }
            
            if (targetText != NULL) {
                int textLen = strlen(targetText);
                
                // Only add the character if it doesn't exceed the buffer size
                if ((textLen < maxLength) && (key >= 32) && (key <= 125)) {
                    targetText[textLen] = (char)key;
                    targetText[textLen + 1] = '\0';
                }
            }
            
            key = GetCharPressed(); // Check for more characters
        }
        
        // Handle special keys (backspace)
        if (IsKeyPressed(KEY_BACKSPACE)) {
            char *targetText;
            
            switch (activeTextBox) {
                case 1: targetText = tempMatiere; break;
                case 2: targetText = tempDate; break;
                case 3: targetText = tempDuree; break;
                case 4: targetText = tempPriorite; break;
                default: targetText = NULL; break;
            }
            
            if (targetText != NULL) {
                int textLen = strlen(targetText);
                
                if (textLen > 0) {
                    targetText[textLen - 1] = '\0';
                }
            }
        }
        
        // Tab key to move between fields
        if (IsKeyPressed(KEY_TAB)) {
            activeTextBox = (activeTextBox % 4) + 1; // Cycle through 1-4
        }
    }
    
    // Buttons
    if (GuiButton((Rectangle){x + 130, y + 210, 100, 30}, "Enregistrer")) {
        // Validate inputs
        if (strlen(tempMatiere) > 0 && strlen(tempDate) > 0 && 
            strlen(tempDuree) > 0 && strlen(tempPriorite) > 0) {
            
            int duree = atoi(tempDuree);
            int priorite = atoi(tempPriorite);
            
            // Basic validation
            if (duree > 0 && priorite >= 1 && priorite <= 5) {
                modifierSeance(selectedSeance, tempMatiere, tempDate, duree, priorite);
                showEditPanel = false;
                activeTextBox = 0; // Reset active textbox
            }
        }
    }
    
    if (GuiButton((Rectangle){x + 240, y + 210, 100, 30}, "Annuler")) {
        showEditPanel = false;
        activeTextBox = 0; // Reset active textbox
    }
}

// Draw the search panel
void DrawSearchPanel(void) {
    int panelWidth = 500;
    int panelHeight = 400;
    int x = (SCREEN_WIDTH - panelWidth) / 2;
    int y = (SCREEN_HEIGHT - panelHeight) / 2;
    
    // Panel background
    DrawRectangle(x, y, panelWidth, panelHeight, ColorAlpha(RAYWHITE, 0.9f));
    DrawRectangleLines(x, y, panelWidth, panelHeight, DARKGRAY);
    DrawText("Rechercher une séance", x + 20, y + 20, 20, DARKGRAY);
    
    // Search options
    GuiLabel((Rectangle){x + 20, y + 60, 100, 25}, "Rechercher par:");
    GuiCheckBox((Rectangle){x + 130, y + 60, 20, 20}, "Date", &searchByDate);
    
    // Search text box
    GuiLabel((Rectangle){x + 20, y + 90, 100, 25}, searchByDate ? "Date (JJ/MM/AAAA):" : "Matière:");
    Rectangle searchRect = (Rectangle){x + 130, y + 90, 250, 25};
    
    if (GuiTextBox(searchRect, searchTerm, 49, (activeTextBox == 5))) {
        activeTextBox = 5;
    }
    
    // Check for mouse clicks to set focus
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        
        if (CheckCollisionPointRec(mousePos, searchRect)) activeTextBox = 5;
        else if (!CheckCollisionPointRec(mousePos, (Rectangle){x, y, panelWidth, panelHeight})) {
            activeTextBox = 0; // Click outside the panel
        }
    }
    
    // Handle keyboard input for the search textbox
    if (activeTextBox == 5) {
        int key = GetCharPressed();
        while (key > 0) {
            int textLen = strlen(searchTerm);
            
            // Only add the character if it doesn't exceed the buffer size
            if ((textLen < 48) && (key >= 32) && (key <= 125)) {
                searchTerm[textLen] = (char)key;
                searchTerm[textLen + 1] = '\0';
            }
            
            key = GetCharPressed(); // Check for more characters
        }
        
        // Handle special keys (backspace)
        if (IsKeyPressed(KEY_BACKSPACE)) {
            int textLen = strlen(searchTerm);
            
            if (textLen > 0) {
                searchTerm[textLen - 1] = '\0';
            }
        }
    }
    
    // Search button
    if (GuiButton((Rectangle){x + 390, y + 90, 80, 25}, "Rechercher")) {
        SearchSessions();
    }
    
    // Results
    DrawText("Résultats:", x + 20, y + 130, 16, DARKGRAY);
    
    Rectangle listArea = {x + 20, y + 150, panelWidth - 40, 180};
    DrawRectangleRec(listArea, LIGHTGRAY);
    
    for (int i = 0; i < numSearchResults; i++) {
        int idx = searchResults[i];
        int yPos = y + 155 + i * 25;
        
        char resultText[200];
        sprintf(resultText, "%s | %s | %d min | Priorité %d", 
                planning[idx].matiere, 
                planning[idx].date, 
                planning[idx].duree, 
                planning[idx].priorite);
        
        DrawText(resultText, x + 25, yPos, 16, BLACK);
        
        // Select result on click
        Rectangle itemRect = {x + 20, yPos - 2, panelWidth - 40, 25};
        if (CheckCollisionPointRec(GetMousePosition(), itemRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedSeance = idx;
            showSearchPanel = false;
            activeTextBox = 0; // Reset active textbox
        }
    }
    
    // Close button
    if (GuiButton((Rectangle){x + panelWidth - 100, y + panelHeight - 40, 80, 30}, "Fermer")) {
        showSearchPanel = false;
        activeTextBox = 0; // Reset active textbox
    }
}

// Search for sessions
void SearchSessions(void) {
    numSearchResults = 0;
    
    if (searchByDate) {
        // Search by date
        rechercherSeanceParDate(searchTerm, searchResults, &numSearchResults);
    } else {
        // Search by subject
        rechercherSeanceParMatiere(searchTerm, searchResults, &numSearchResults);
    }
}

// DrawDeleteConfirm Function
void DrawDeleteConfirm(void) {
    int panelWidth = 300;
    int panelHeight = 150;
    int x = (SCREEN_WIDTH - panelWidth) / 2;
    int y = (SCREEN_HEIGHT - panelHeight) / 2;
    
    // Panel background
    DrawRectangle(x, y, panelWidth, panelHeight, ColorAlpha(RAYWHITE, 0.9f));
    DrawRectangleLines(x, y, panelWidth, panelHeight, DARKGRAY);
    DrawText("Confirmer la suppression", x + 20, y + 20, 20, DARKGRAY);
    
    char confirmText[100];
    sprintf(confirmText, "Supprimer la séance de %s ?", planning[selectedSeance].matiere);
    DrawText(confirmText, x + 20, y + 60, 16, DARKGRAY);
    
    // Buttons
    if (GuiButton((Rectangle){x + 60, y + 100, 80, 30}, "Oui")) {
        supprimerSeance(selectedSeance);
        showDeleteConfirm = false;
    }
    
    if (GuiButton((Rectangle){x + 160, y + 100, 80, 30}, "Non")) {
        showDeleteConfirm = false;
    }
}

// reset ActivateTextBox when panels are closed
void ResetActiveTextBox(void) {
    if (!showAddPanel && !showEditPanel && !showSearchPanel) {
        activeTextBox = 0;
    }
}