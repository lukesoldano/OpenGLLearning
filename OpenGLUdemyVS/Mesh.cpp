#include "Mesh.hpp"

Mesh::Mesh(std::string&& debug_name) :
    m_debug_name(std::move(debug_name))
{

}

Mesh::~Mesh()
{
    clear_mesh();
}

void Mesh::create_mesh(GLfloat* vertices, unsigned int* indices, size_t num_vertices, size_t num_indices)
{
	m_index_count = num_indices;

    {
        glGenVertexArrays(1, &m_VAO_id);
        glBindVertexArray(m_VAO_id);

        glGenBuffers(1, &m_EBO_id);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO_id);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * num_indices, (void*)indices, GL_STATIC_DRAW);

        glGenBuffers(1, &m_VBO_id);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO_id);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * num_vertices, (void*)vertices, GL_STATIC_DRAW);

        // x, y, z coordinate data
        glVertexAttribPointer(
            0 /* Value going to location 0 in shader */, 
            3 /* # values at a time - x,y,z */, 
            GL_FLOAT, 
            GL_FALSE, 
            sizeof(vertices[0]) * 8 /* Packing 3 coordinates + u,v */, 
            0 /* offset */
        );
        glEnableVertexAttribArray(0 /* Value going to location 0 in shader */);

        // u, v texture data
        glVertexAttribPointer(
            1, 
            2, 
            GL_FLOAT, 
            GL_FALSE, 
            sizeof(vertices[0]) * 8, 
            (void*)(sizeof(vertices[0]) * 3)
        );
        glEnableVertexAttribArray(1);

        // normal data
        glVertexAttribPointer(
           2,
           3,
           GL_FLOAT,
           GL_FALSE,
           sizeof(vertices[0]) * 8,
           (void*)(sizeof(vertices[0]) * 5)
        );
        glEnableVertexAttribArray(2);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

        glBindVertexArray(0);
    }
}

void Mesh::render_mesh()
{
    glBindVertexArray(m_VAO_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO_id);
    glDrawElements(GL_TRIANGLES, m_index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Mesh::clear_mesh()
{
    if (m_EBO_id != 0)
    {
        glDeleteBuffers(1, &m_EBO_id);
        m_EBO_id = 0;
    }

    if (m_VBO_id != 0)
    {
        glDeleteBuffers(1, &m_VBO_id);
        m_VBO_id = 0;
    }

    if (m_VAO_id != 0)
    {
        glDeleteVertexArrays(1, &m_EBO_id);
        m_VAO_id = 0;
    }

    m_index_count = 0;
}
