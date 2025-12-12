#include "Mesh.h"

#include "Object3D.h"

template <typename T>
unsigned Mesh<T>::getElementsCount() const
{
	return elementsCount;
}

template <typename T>
Mesh<T>::Mesh()
	: openGLRender(ShaderProgram())
{
}

template <typename T>
Mesh<T>::Mesh(std::vector<T> vertices, 
		   IndexCollection indices, 
	       ShaderProgram shaderProgram)
	: openGLRender(shaderProgram, 
				   new ElementDraw(indices.size())),
	  elementsCount(indices.size())
{
	openGLRender.setBufferData(vertices, indices);
}

template <typename T>
Mesh<T>::Mesh(const Mesh& other)
	: openGLRender(other.openGLRender), elementsCount(other.elementsCount)
{
	
}

template <typename T>
Mesh<T>::Mesh(Mesh&& other) noexcept
	: Mesh()
{
	swap(*this, other);
}

template <typename T>
Mesh<T>& Mesh<T>::operator=(Mesh<T> other)
{
	swap(*this, other);

	return *this;
}

TexMesh::TexMesh(VertexCollection vertices, IndexCollection indices, ShaderProgram shaderProgram,
	const TextureCollection& textures)
		: Mesh<Vertex>(std::move(vertices), std::move(indices), std::move(shaderProgram))
{
	for (auto&& tex: textures)
	{
		openGLRender.addTexture(tex);
	}
}

void TexMesh::addTexture(OpenGLRender::Texture texture)
{
	openGLRender.addTexture(texture);
}

template <typename T>
void Mesh<T>::draw(const glm::mat4 modelMat)
{
	openGLRender.draw(modelMat);
}

template <typename T>
OpenGLRender& Mesh<T>::getOpenGLRender()
{
	return openGLRender;
}

template class Mesh<Vertex>;
template class Mesh<ColVert>;
template class Mesh<TexVert>;
template class Mesh<PosVert>;