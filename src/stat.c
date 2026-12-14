#include "stat.h"

const char* stat_full_string(enum stat_t stat) {
    switch (stat) {
        case STR: return "STRENGTH";
        case AGI: return "AGILITY";
        case CHA: return "CHARISMA";
        case MAG: return "MAGIC";
        case WIT: return "WIT";
        case LUC: return "LUCK";
        case STAT_COUNT:
        default:  return "ERROR";
    }
}

const char* stat_short_string(enum stat_t stat) {
    switch (stat) {
        case STR: return "STR";
        case AGI: return "AGI";
        case CHA: return "CHA";
        case MAG: return "MAG";
        case WIT: return "WIT";
        case LUC: return "LUC";
        case STAT_COUNT:
        default:  return "ERR";
    }
}

const char* requirement_full_string(enum requirement_t requirement) {
    switch (requirement) {
        case NONE:    return "NONE";
        case ZERO:    return "ZERO";
        case LOW:     return "LOW";
        case MIDDLE:  return "MIDDLE";
        case HIGH:    return "HIGH";
        case EXTREME: return "EXTREME";
        case REQUIREMENT_COUNT:
        default:      return "ERROR";
    }
}

const char* requirement_short_string(enum requirement_t requirement) {
    switch (requirement) {
        case NONE:    return "NON";
        case ZERO:    return "ZER";
        case LOW:     return "LOW";
        case MIDDLE:  return "MID";
        case HIGH:    return "HIG";
        case EXTREME: return "EXT";
        case REQUIREMENT_COUNT:
        default:      return "ERR";
    }
}

unsigned int requirement_level(enum requirement_t requirement) {
    switch (requirement) {
        case ZERO:    return 0;
        case LOW:     return 5;
        case MIDDLE:  return 10;
        case HIGH:    return 15;
        case EXTREME: return 20;
        case NONE:    return 25;
        case REQUIREMENT_COUNT:
        default:      return 0;
    }
}

enum requirement_t next_requirement(enum requirement_t requirement) {
    switch (requirement) {
        case NONE:    return NONE;
        case ZERO:    return LOW;
        case LOW:     return MIDDLE;
        case MIDDLE:  return HIGH;
        case HIGH:    return EXTREME;
        case EXTREME: return EXTREME;
        case REQUIREMENT_COUNT:
        default:      return NONE;
    }
}