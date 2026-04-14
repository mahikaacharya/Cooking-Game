#ifndef RECIPEDATA_H
#define RECIPEDATA_H

#include <QString>
#include <QMap>

enum class Level {
    CriticalLow,
    Low,
    Good,
    High,
    CriticalHigh
};

struct IngredientResult {
    Level level;
    QString feedback;
    bool isCritical() const {
        return level == Level::CriticalLow || level == Level::CriticalHigh;
    }
};

struct Thresholds {
    float critLow;
    float low;
    float high;
    float critHigh;
};

#endif // RECIPEDATA_H
