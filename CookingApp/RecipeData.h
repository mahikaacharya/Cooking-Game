/**
 * @file RecipeData.h
 * @brief Global definitions for culinary science simulation results.
 *
 * @author Mahika Acharya
 * @version 04.14.2026
 */

#ifndef RECIPEDATA_H
#define RECIPEDATA_H

#include <QString>
#include <QMap>

/**
 * @brief Represents the qualititative state of an ingredient ratio.
 */
enum class Level {
    CriticalLow, // Ingredient missing or too low for a reaction
    Low,         // Below ideal ratio, may cause texture/flavor issues
    Good,        // Within ideal scientific range for the recipe
    High,        // Above ideal ratio, may dominate or weaken structure
    CriticalHigh // Way too high, likely cuases chemical/structural failure
};

/**
 * @brief Encapsulates the evaluation of a single ingredients weight ratio.
 */
struct IngredientResult {
    /**
     * @brief The classified level based on thresholds.
     */
    Level level;

    /**
     * @brief Explanation of the current level.
     */
    QString feedback;

    /**
     * @brief Sees if the ingredient level is in a failure state.
     * @return True if the level is either CriticalLow or CriticalHigh.
     */
    bool isCritical() const {
        return level == Level::CriticalLow || level == Level::CriticalHigh;
    }
};

/**
 * @brief The percentage based thresholds used to classify the ingredient levels.
 */
struct Thresholds {
    float critLow;  // upper bound for CriticalLow
    float low;      // upper bound for Low
    float high;     // upper bound for Good
    float critHigh; // upper bound for High
};

#endif // RECIPEDATA_H
