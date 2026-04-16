#include "RecipeManager.h"
#include "BreadRecipe.h"
#include "SugarCookiesRecipe.h"
#include "CaramelRecipe.h"
#include "VinaigretteRecipe.h"
#include "CheesecakeRecipe.h"

RecipeManager::RecipeManager(){
    loadRecipes();
}

RecipeManager::~RecipeManager() {
    qDeleteAll(m_recipes);
    m_recipes.clear();
}

void RecipeManager::loadRecipes(){
    m_recipes.append(new BreadRecipe());
    m_recipes.append(new SugarCookiesRecipe());
    m_recipes.append(new CaramelRecipe());
    m_recipes.append(new VinaigretteRecipe());
    m_recipes.append(new CheesecakeRecipe());
}

QList<Recipe*> RecipeManager::getAllRecipes() const {
    return m_recipes;
}

Recipe* RecipeManager::getRecipe(const QString& name) const {
    for(Recipe* recipe : m_recipes) {
        if(recipe->getName() == name) {
            return recipe;
        }
    }
    return nullptr;
}

