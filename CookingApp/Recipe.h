#ifndef RECIPE_H
#define RECIPE_H

#include "RecipeData.h"
#include "Ingredient.h"
#include <QString>
#include <QList>
#include <QMap>

class Recipe {

public:
    Recipe(QString name, QString scienceConcept);

    void addIngredient(const Ingredient& ingredient);

    QString getName() const;
    QString getScienceConcept() const;
    QList<Ingredient> getIncredients() const;

    struct EvaluationResult {
        QMap<QString, IngredientResult> ingredientResults;
        QStringList interactionWarnings;
        QString outcome;
    };

    EvaluationResult evaluate(QMap<QString, float> userInputs) const;

protected:
    virtual QString decideOutcome(const QMap<QString, IngredientResult>& results,
                                  const QStringList& warnings) const;

    virtual QStringList examineInteractions(const QMap<QString, float>& inputs,
                                            const QMap<QString, IngredientResult>& results) const;

private:
    QString m_name;
    QString m_scienceConcept;
};

#endif // RECIPE_H
