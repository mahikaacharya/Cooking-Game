/**
 * @file RecipeManager.cpp
 * @brief Handles the instantiation and memory management of all
 * culinary science challenges, providing a clean interface for the UI to
 * get available experiments.
 *
 * @author Mahika Acharya
 * @version 04/19/2026
 */

#include "RecipeManager.h"
#include "BreadRecipe.h"
#include "SugarCookiesRecipe.h"
#include "CaramelRecipe.h"
#include "VinaigretteRecipe.h"
#include "CheesecakeRecipe.h"

// Constructor
RecipeManager::RecipeManager()
{
    loadRecipes();
}

// Destructor
RecipeManager::~RecipeManager()
{
    qDeleteAll(m_recipes);
    m_recipes.clear();
}

// Instantiates and adds recipe to registry
void RecipeManager::loadRecipes()
{
    m_recipes.append(new BreadRecipe());
    m_recipes.append(new SugarCookiesRecipe());
    m_recipes.append(new CaramelRecipe());
    m_recipes.append(new VinaigretteRecipe());
    m_recipes.append(new CheesecakeRecipe());
}

// Gets list of available recipes
QList<Recipe*> RecipeManager::getAllRecipes() const
{
    return m_recipes;
}

// Searches registry for specific recipe
Recipe* RecipeManager::getRecipe(const QString& name) const
{
    for(Recipe* recipe : m_recipes) {
        if(recipe->getName() == name) {
            return recipe;
        }
    }
    return nullptr;
}
