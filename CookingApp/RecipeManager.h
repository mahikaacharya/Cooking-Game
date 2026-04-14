#ifndef RECIPEMANAGER_H
#define RECIPEMANAGER_H

#include "Recipe.h"
#include <QList>
#include <QString>

class RecipeManager {

public:
    RecipeManager();
    ~RecipeManager();
    Recipe* getRecipe(const QString& name) const;
    QList<Recipe*> getAllRecipes() const;

private:
    QList<Recipe*> m_recipes;
    void loadRecipes();
};

#endif // RECIPEMANAGER_H
