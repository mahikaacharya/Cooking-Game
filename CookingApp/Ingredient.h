#ifndef INGREDIENT_H
#define INGREDIENT_H

#include "RecipeData.h"
#include <QString>
#include <QMap>

class Ingredient {

public:
    Ingredient(QString name, QString unit, Thresholds thresholds, QMap<Level, QString> feedback);

    QString getName() const;
    QString getUnit() const;
    IngredientResult evaluate(float ratio) const;

private:
    QString m_name;
    QString m_unit;
    Thresholds m_thresholds;
    QMap<Level, QString> m_feedback;
};

#endif // INGREDIENT_H
