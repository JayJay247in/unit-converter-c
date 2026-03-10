/*
 * ============================================================
 *  UNIT CONVERTER IN C
 *  C Projects Series — Project #5 (Beginner-Intermediate)
 *
 *  Concepts: function pointer tables, modular design,
 *            floating-point math, nested menus, input
 *            validation, conversion history, 50+ conversions
 *
 *  Categories: Temperature, Length, Weight, Speed,
 *              Area, Volume, Time, Data Storage
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ──────────────────────────────────────────
   CONSTANTS
────────────────────────────────────────── */
#define MAX_HISTORY   20
#define LINE          "------------------------------------------------------------\n"
#define SLINE         "--------------------------------------------\n"

/* ──────────────────────────────────────────
   STRUCT — one history entry
────────────────────────────────────────── */
typedef struct {
    char  category[20];
    char  label[60];
    float input;
    float output;
} HistoryEntry;

/* ──────────────────────────────────────────
   STRUCT — one conversion option
   Uses a function pointer for the formula.
   This replaces giant switch statements.
────────────────────────────────────────── */
typedef struct {
    const char *label;               /* display name            */
    const char *from_unit;           /* e.g. "°C"               */
    const char *to_unit;             /* e.g. "°F"               */
    float (*convert)(float);         /* pointer to the function */
} Conversion;

/* ──────────────────────────────────────────
   GLOBALS
────────────────────────────────────────── */
HistoryEntry history[MAX_HISTORY];
int          history_count = 0;

/* ──────────────────────────────────────────
   UTILITY — clear screen
────────────────────────────────────────── */
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ──────────────────────────────────────────
   UTILITY — flush input buffer
────────────────────────────────────────── */
void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ──────────────────────────────────────────
   UTILITY — section header
────────────────────────────────────────── */
void print_header(const char *title) {
    printf("\n");
    printf(LINE);
    printf("  %s\n", title);
    printf(LINE);
}

/* ──────────────────────────────────────────
   HISTORY — save one conversion result
────────────────────────────────────────── */
void save_history(const char *cat, const char *label,
                  float in, float out) {
    if (history_count < MAX_HISTORY) {
        strncpy(history[history_count].category, cat,  19);
        strncpy(history[history_count].label,    label, 59);
        history[history_count].input  = in;
        history[history_count].output = out;
        history_count++;
    } else {
        /* Shift left, drop oldest */
        for (int i = 0; i < MAX_HISTORY - 1; i++)
            history[i] = history[i + 1];
        strncpy(history[MAX_HISTORY-1].category, cat,  19);
        strncpy(history[MAX_HISTORY-1].label,    label, 59);
        history[MAX_HISTORY-1].input  = in;
        history[MAX_HISTORY-1].output = out;
    }
}

/* ──────────────────────────────────────────
   HISTORY — display all saved conversions
────────────────────────────────────────── */
void show_history() {
    print_header("CONVERSION HISTORY (Last 20)");

    if (history_count == 0) {
        printf("  No conversions yet.\n");
        return;
    }

    printf("  %-5s  %-14s  %-35s  Result\n", "#", "Category", "Conversion");
    printf(LINE);

    for (int i = 0; i < history_count; i++) {
        printf("  [%2d]  %-14s  %-35s  %.4f → %.4f\n",
               i + 1,
               history[i].category,
               history[i].label,
               history[i].input,
               history[i].output);
    }
    printf(LINE);
}

/* ============================================================
   TEMPERATURE CONVERSION FUNCTIONS
   ============================================================ */
float celsius_to_fahrenheit(float c) { return (c * 9.0f / 5.0f) + 32.0f; }
float fahrenheit_to_celsius(float f) { return (f - 32.0f) * 5.0f / 9.0f; }
float celsius_to_kelvin(float c)     { return c + 273.15f; }
float kelvin_to_celsius(float k)     { return k - 273.15f; }
float fahrenheit_to_kelvin(float f)  { return (f - 32.0f) * 5.0f / 9.0f + 273.15f; }
float kelvin_to_fahrenheit(float k)  { return (k - 273.15f) * 9.0f / 5.0f + 32.0f; }
float celsius_to_rankine(float c)    { return (c + 273.15f) * 9.0f / 5.0f; }
float fahrenheit_to_rankine(float f) { return f + 459.67f; }

/* ============================================================
   LENGTH CONVERSION FUNCTIONS
   ============================================================ */
float km_to_miles(float v)       { return v * 0.621371f; }
float miles_to_km(float v)       { return v / 0.621371f; }
float cm_to_meters(float v)      { return v / 100.0f; }
float meters_to_cm(float v)      { return v * 100.0f; }
float meters_to_feet(float v)    { return v * 3.28084f; }
float feet_to_meters(float v)    { return v / 3.28084f; }
float inches_to_cm(float v)      { return v * 2.54f; }
float cm_to_inches(float v)      { return v / 2.54f; }
float miles_to_feet(float v)     { return v * 5280.0f; }
float feet_to_miles(float v)     { return v / 5280.0f; }
float km_to_meters(float v)      { return v * 1000.0f; }
float meters_to_km(float v)      { return v / 1000.0f; }
float nautical_to_km(float v)    { return v * 1.852f; }
float km_to_nautical(float v)    { return v / 1.852f; }

/* ============================================================
   WEIGHT CONVERSION FUNCTIONS
   ============================================================ */
float kg_to_pounds(float v)      { return v * 2.20462f; }
float pounds_to_kg(float v)      { return v / 2.20462f; }
float grams_to_kg(float v)       { return v / 1000.0f; }
float kg_to_grams(float v)       { return v * 1000.0f; }
float kg_to_tonnes(float v)      { return v / 1000.0f; }
float tonnes_to_kg(float v)      { return v * 1000.0f; }
float pounds_to_ounces(float v)  { return v * 16.0f; }
float ounces_to_pounds(float v)  { return v / 16.0f; }
float grams_to_ounces(float v)   { return v * 0.035274f; }
float ounces_to_grams(float v)   { return v / 0.035274f; }
float kg_to_stones(float v)      { return v * 0.157473f; }
float stones_to_kg(float v)      { return v / 0.157473f; }

/* ============================================================
   SPEED CONVERSION FUNCTIONS
   ============================================================ */
float kmh_to_mph(float v)        { return v * 0.621371f; }
float mph_to_kmh(float v)        { return v / 0.621371f; }
float ms_to_kmh(float v)         { return v * 3.6f; }
float kmh_to_ms(float v)         { return v / 3.6f; }
float knots_to_kmh(float v)      { return v * 1.852f; }
float kmh_to_knots(float v)      { return v / 1.852f; }
float ms_to_mph(float v)         { return v * 2.23694f; }
float mph_to_ms(float v)         { return v / 2.23694f; }

/* ============================================================
   AREA CONVERSION FUNCTIONS
   ============================================================ */
float sqm_to_sqft(float v)       { return v * 10.7639f; }
float sqft_to_sqm(float v)       { return v / 10.7639f; }
float hectares_to_acres(float v) { return v * 2.47105f; }
float acres_to_hectares(float v) { return v / 2.47105f; }
float sqkm_to_sqmiles(float v)   { return v * 0.386102f; }
float sqmiles_to_sqkm(float v)   { return v / 0.386102f; }
float sqcm_to_sqm(float v)       { return v / 10000.0f; }
float sqm_to_sqcm(float v)       { return v * 10000.0f; }

/* ============================================================
   VOLUME CONVERSION FUNCTIONS
   ============================================================ */
float liters_to_gallons(float v) { return v * 0.264172f; }
float gallons_to_liters(float v) { return v / 0.264172f; }
float ml_to_liters(float v)      { return v / 1000.0f; }
float liters_to_ml(float v)      { return v * 1000.0f; }
float cups_to_ml(float v)        { return v * 236.588f; }
float ml_to_cups(float v)        { return v / 236.588f; }
float tbsp_to_ml(float v)        { return v * 14.7868f; }
float ml_to_tbsp(float v)        { return v / 14.7868f; }
float liters_to_pints(float v)   { return v * 2.11338f; }
float pints_to_liters(float v)   { return v / 2.11338f; }

/* ============================================================
   TIME CONVERSION FUNCTIONS
   ============================================================ */
float seconds_to_minutes(float v) { return v / 60.0f; }
float minutes_to_seconds(float v) { return v * 60.0f; }
float minutes_to_hours(float v)   { return v / 60.0f; }
float hours_to_minutes(float v)   { return v * 60.0f; }
float hours_to_days(float v)      { return v / 24.0f; }
float days_to_hours(float v)      { return v * 24.0f; }
float days_to_weeks(float v)      { return v / 7.0f; }
float weeks_to_days(float v)      { return v * 7.0f; }
float days_to_years(float v)      { return v / 365.25f; }
float years_to_days(float v)      { return v * 365.25f; }

/* ============================================================
   DATA STORAGE CONVERSION FUNCTIONS
   ============================================================ */
float bytes_to_kb(float v)       { return v / 1024.0f; }
float kb_to_bytes(float v)       { return v * 1024.0f; }
float kb_to_mb(float v)          { return v / 1024.0f; }
float mb_to_kb(float v)          { return v * 1024.0f; }
float mb_to_gb(float v)          { return v / 1024.0f; }
float gb_to_mb(float v)          { return v * 1024.0f; }
float gb_to_tb(float v)          { return v / 1024.0f; }
float tb_to_gb(float v)          { return v * 1024.0f; }
float bits_to_bytes(float v)     { return v / 8.0f; }
float bytes_to_bits(float v)     { return v * 8.0f; }

/* ============================================================
   CONVERSION TABLES — function pointer arrays
   Each entry: { label, from_unit, to_unit, function_ptr }
   ============================================================ */

Conversion temp_conversions[] = {
    { "Celsius → Fahrenheit",  "°C",  "°F",  celsius_to_fahrenheit },
    { "Fahrenheit → Celsius",  "°F",  "°C",  fahrenheit_to_celsius },
    { "Celsius → Kelvin",      "°C",  "K",   celsius_to_kelvin     },
    { "Kelvin → Celsius",      "K",   "°C",  kelvin_to_celsius     },
    { "Fahrenheit → Kelvin",   "°F",  "K",   fahrenheit_to_kelvin  },
    { "Kelvin → Fahrenheit",   "K",   "°F",  kelvin_to_fahrenheit  },
    { "Celsius → Rankine",     "°C",  "°R",  celsius_to_rankine    },
    { "Fahrenheit → Rankine",  "°F",  "°R",  fahrenheit_to_rankine },
};

Conversion length_conversions[] = {
    { "Kilometers → Miles",       "km",   "mi",  km_to_miles     },
    { "Miles → Kilometers",       "mi",   "km",  miles_to_km     },
    { "Centimeters → Meters",     "cm",   "m",   cm_to_meters    },
    { "Meters → Centimeters",     "m",    "cm",  meters_to_cm    },
    { "Meters → Feet",            "m",    "ft",  meters_to_feet  },
    { "Feet → Meters",            "ft",   "m",   feet_to_meters  },
    { "Inches → Centimeters",     "in",   "cm",  inches_to_cm    },
    { "Centimeters → Inches",     "cm",   "in",  cm_to_inches    },
    { "Miles → Feet",             "mi",   "ft",  miles_to_feet   },
    { "Feet → Miles",             "ft",   "mi",  feet_to_miles   },
    { "Kilometers → Meters",      "km",   "m",   km_to_meters    },
    { "Meters → Kilometers",      "m",    "km",  meters_to_km    },
    { "Nautical Miles → KM",      "nmi",  "km",  nautical_to_km  },
    { "Kilometers → Nautical Mi", "km",   "nmi", km_to_nautical  },
};

Conversion weight_conversions[] = {
    { "Kilograms → Pounds",    "kg",  "lb",  kg_to_pounds    },
    { "Pounds → Kilograms",    "lb",  "kg",  pounds_to_kg    },
    { "Grams → Kilograms",     "g",   "kg",  grams_to_kg     },
    { "Kilograms → Grams",     "kg",  "g",   kg_to_grams     },
    { "Kilograms → Tonnes",    "kg",  "t",   kg_to_tonnes    },
    { "Tonnes → Kilograms",    "t",   "kg",  tonnes_to_kg    },
    { "Pounds → Ounces",       "lb",  "oz",  pounds_to_ounces},
    { "Ounces → Pounds",       "oz",  "lb",  ounces_to_pounds},
    { "Grams → Ounces",        "g",   "oz",  grams_to_ounces },
    { "Ounces → Grams",        "oz",  "g",   ounces_to_grams },
    { "Kilograms → Stones",    "kg",  "st",  kg_to_stones    },
    { "Stones → Kilograms",    "st",  "kg",  stones_to_kg    },
};

Conversion speed_conversions[] = {
    { "km/h → mph",      "km/h",   "mph",   kmh_to_mph    },
    { "mph → km/h",      "mph",    "km/h",  mph_to_kmh    },
    { "m/s → km/h",      "m/s",    "km/h",  ms_to_kmh     },
    { "km/h → m/s",      "km/h",   "m/s",   kmh_to_ms     },
    { "Knots → km/h",    "knots",  "km/h",  knots_to_kmh  },
    { "km/h → Knots",    "km/h",   "knots", kmh_to_knots  },
    { "m/s → mph",       "m/s",    "mph",   ms_to_mph     },
    { "mph → m/s",       "mph",    "m/s",   mph_to_ms     },
};

Conversion area_conversions[] = {
    { "Sq Meters → Sq Feet",    "m²",    "ft²",   sqm_to_sqft       },
    { "Sq Feet → Sq Meters",    "ft²",   "m²",    sqft_to_sqm       },
    { "Hectares → Acres",       "ha",    "ac",    hectares_to_acres  },
    { "Acres → Hectares",       "ac",    "ha",    acres_to_hectares  },
    { "Sq KM → Sq Miles",       "km²",   "mi²",   sqkm_to_sqmiles   },
    { "Sq Miles → Sq KM",       "mi²",   "km²",   sqmiles_to_sqkm   },
    { "Sq CM → Sq Meters",      "cm²",   "m²",    sqcm_to_sqm       },
    { "Sq Meters → Sq CM",      "m²",    "cm²",   sqm_to_sqcm       },
};

Conversion volume_conversions[] = {
    { "Liters → Gallons",    "L",    "gal",  liters_to_gallons },
    { "Gallons → Liters",    "gal",  "L",    gallons_to_liters },
    { "Milliliters → Liters","mL",   "L",    ml_to_liters      },
    { "Liters → Milliliters","L",    "mL",   liters_to_ml      },
    { "Cups → Milliliters",  "cup",  "mL",   cups_to_ml        },
    { "Milliliters → Cups",  "mL",   "cup",  ml_to_cups        },
    { "Tablespoons → mL",    "tbsp", "mL",   tbsp_to_ml        },
    { "mL → Tablespoons",    "mL",   "tbsp", ml_to_tbsp        },
    { "Liters → Pints",      "L",    "pt",   liters_to_pints   },
    { "Pints → Liters",      "pt",   "L",    pints_to_liters   },
};

Conversion time_conversions[] = {
    { "Seconds → Minutes",  "sec",  "min",  seconds_to_minutes },
    { "Minutes → Seconds",  "min",  "sec",  minutes_to_seconds },
    { "Minutes → Hours",    "min",  "hr",   minutes_to_hours   },
    { "Hours → Minutes",    "hr",   "min",  hours_to_minutes   },
    { "Hours → Days",       "hr",   "day",  hours_to_days      },
    { "Days → Hours",       "day",  "hr",   days_to_hours      },
    { "Days → Weeks",       "day",  "wk",   days_to_weeks      },
    { "Weeks → Days",       "wk",   "day",  weeks_to_days      },
    { "Days → Years",       "day",  "yr",   days_to_years      },
    { "Years → Days",       "yr",   "day",  years_to_days      },
};

Conversion data_conversions[] = {
    { "Bytes → Kilobytes",      "B",   "KB",  bytes_to_kb   },
    { "Kilobytes → Bytes",      "KB",  "B",   kb_to_bytes   },
    { "Kilobytes → Megabytes",  "KB",  "MB",  kb_to_mb      },
    { "Megabytes → Kilobytes",  "MB",  "KB",  mb_to_kb      },
    { "Megabytes → Gigabytes",  "MB",  "GB",  mb_to_gb      },
    { "Gigabytes → Megabytes",  "GB",  "MB",  gb_to_mb      },
    { "Gigabytes → Terabytes",  "GB",  "TB",  gb_to_tb      },
    { "Terabytes → Gigabytes",  "TB",  "GB",  tb_to_gb      },
    { "Bits → Bytes",           "bit", "B",   bits_to_bytes },
    { "Bytes → Bits",           "B",   "bit", bytes_to_bits },
};

/* ──────────────────────────────────────────
   GENERIC CATEGORY RUNNER
   Takes any Conversion array + its size.
   Prints numbered list, reads choice,
   runs the function pointer, saves history.
   No switch needed — the table does the work.
────────────────────────────────────────── */
void run_category(const char *category_name,
                  Conversion  table[],
                  int         count) {

    print_header(category_name);

    /* Print numbered list from the table */
    for (int i = 0; i < count; i++) {
        printf("  [%2d]  %s\n", i + 1, table[i].label);
    }
    printf("\n  Choice (0 to go back): ");

    int choice;
    if (scanf("%d", &choice) != 1) {
        flush_input();
        printf("  [!] Invalid input.\n");
        return;
    }
    flush_input();

    if (choice == 0) return;

    if (choice < 1 || choice > count) {
        printf("  [!] Enter a number between 1 and %d.\n", count);
        return;
    }

    Conversion *c = &table[choice - 1];

    /* Get the value to convert */
    float value;
    printf("\n  Enter value (%s): ", c->from_unit);
    if (scanf("%f", &value) != 1) {
        flush_input();
        printf("  [!] Invalid number.\n");
        return;
    }
    flush_input();

    /* Call the conversion via the function pointer */
    float result = c->convert(value);

    /* Display result */
    printf("\n");
    printf(SLINE);
    printf("  %.6g %s  =  %.6g %s\n",
           value, c->from_unit, result, c->to_unit);
    printf(SLINE);
    printf("  (%s)\n", c->label);

    /* Save to history */
    save_history(category_name, c->label, value, result);
}

/* ──────────────────────────────────────────
   MAIN MENU
────────────────────────────────────────── */
void print_main_menu() {
    printf("\n");
    printf(LINE);
    printf("   UNIT CONVERTER  (C Project #5)  —  50+ Conversions\n");
    printf(LINE);
    printf("  [1]  Temperature  (8 conversions)\n");
    printf("  [2]  Length       (14 conversions)\n");
    printf("  [3]  Weight       (12 conversions)\n");
    printf("  [4]  Speed        (8 conversions)\n");
    printf("  [5]  Area         (8 conversions)\n");
    printf("  [6]  Volume       (10 conversions)\n");
    printf("  [7]  Time         (10 conversions)\n");
    printf("  [8]  Data Storage (10 conversions)\n");
    printf("  [9]  Conversion history\n");
    printf("  [0]  Exit\n");
    printf("\n  Choice: ");
}

/* ──────────────────────────────────────────
   MACRO — array element count
────────────────────────────────────────── */
#define COUNT(arr) (int)(sizeof(arr) / sizeof(arr[0]))

/* ──────────────────────────────────────────
   MAIN
────────────────────────────────────────── */
int main() {
    clear_screen();

    int choice;

    do {
        print_main_menu();

        if (scanf("%d", &choice) != 1) {
            flush_input();
            printf("  [!] Enter a number from the menu.\n");
            choice = -1;
            continue;
        }
        flush_input();

        switch (choice) {
            case 1:
                run_category("TEMPERATURE", temp_conversions,
                             COUNT(temp_conversions));
                break;
            case 2:
                run_category("LENGTH", length_conversions,
                             COUNT(length_conversions));
                break;
            case 3:
                run_category("WEIGHT", weight_conversions,
                             COUNT(weight_conversions));
                break;
            case 4:
                run_category("SPEED", speed_conversions,
                             COUNT(speed_conversions));
                break;
            case 5:
                run_category("AREA", area_conversions,
                             COUNT(area_conversions));
                break;
            case 6:
                run_category("VOLUME", volume_conversions,
                             COUNT(volume_conversions));
                break;
            case 7:
                run_category("TIME", time_conversions,
                             COUNT(time_conversions));
                break;
            case 8:
                run_category("DATA STORAGE", data_conversions,
                             COUNT(data_conversions));
                break;
            case 9:
                show_history();
                break;
            case 0:
                printf("\n  Goodbye!\n\n");
                break;
            default:
                printf("  [!] Enter 0-9.\n");
        }

    } while (choice != 0);

    return 0;
}