#pragma once

#include <smmg/smmg.h>

#include <memory>
#include <string>
#include <vector>

// Un nod al grafului de scena. Transformarea lui este relativa la parinte, deci o piesa
// (rotorul) se misca odata cu tot ce este deasupra ei in ierarhie (elicopterul).
class SceneNode {
public:
    explicit SceneNode(std::string name, const smmg::Model* model = nullptr) : name(std::move(name)), model(model) {}

    // Adauga un copil si intoarce un pointer catre el (nodul parinte il detine).
    SceneNode* AddChild(std::unique_ptr<SceneNode> child)
    {
        child->parent = this;
        children.push_back(std::move(child));
        return children.back().get();
    }

    // TODO (cerinta 2): matricea lumii = matricea lumii parintelui * matricea locala
    // (un nod fara parinte are matricea lumii egala cu cea locala).
    glm::mat4 WorldMatrix() const
    {
        return transform.Matrix();
    }

    // Deseneaza nodul si, recursiv, toti copiii lui.
    void Draw(const smmg::gl::Shader& shader, const glm::mat4& parentWorld = glm::mat4(1.0f)) const
    {
        // TODO (cerinta 2): matricea acestui nod trebuie compusa cu cea a parintelui (parentWorld).
        (void)parentWorld;
        const glm::mat4 world = transform.Matrix();
        if (model) {
            shader.Use();
            shader.Set("uModel", world);
            shader.Set("uNormalMatrix", smmg::Transform::NormalMatrix(world));
            model->Draw(shader);
        }
        // TODO (cerinta 2): desenati recursiv toti copiii, transmitandu-le matricea lumii a acestui nod.
    }

    std::string name;
    smmg::Transform transform;

private:
    const smmg::Model* model = nullptr;
    SceneNode* parent = nullptr;
    std::vector<std::unique_ptr<SceneNode>> children;
};
