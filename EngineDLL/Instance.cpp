#include "Instance.h"
std::vector<Light*> Lights;

/*GLfloat vertices[] =
{ //     COORDINATES     /        COLORS              NORMALS       //
	-0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,     0.0f, -1.0f, 0.0f, // Bottom side
	-0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,    0.0f, -1.0f, 0.0f, // Bottom side
	 0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,    0.0f, -1.0f, 0.0f, // Bottom side
	 0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,    0.0f, -1.0f, 0.0f, // Bottom side

	-0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,    -0.8f, 0.5f,  0.0f, // Left Side
	-0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,   -0.8f, 0.5f,  0.0f, // Left Side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,   -0.8f, 0.5f,  0.0f, // Left Side

	-0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,    0.0f, 0.5f, -0.8f, // Non-facing side
	 0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,    0.0f, 0.5f, -0.8f, // Non-facing side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,    0.0f, 0.5f, -0.8f, // Non-facing side

	 0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,    0.8f, 0.5f,  0.0f, // Right side
	 0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,    0.8f, 0.5f,  0.0f, // Right side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,    0.8f, 0.5f,  0.0f, // Right side

	 0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,    0.0f, 0.5f,  0.8f, // Facing side
	-0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,     0.0f, 0.5f,  0.8f, // Facing side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,    0.0f, 0.5f,  0.8f  // Facing side
};
*/

float cot(double degrees) {
	double radians = degrees * PI / 180.0f; // Convert degrees to radians
	return 1.0f / std::tan(radians);
};



std::vector<Object*> Objects;

std::vector<Object*>& ReturnObjects() {
	return Objects;
}

std::vector<GLuint> IndicesArrayToVector(GLuint* indices, size_t size)
{
	return std::vector<GLuint>(indices, indices + size);
}


std::vector<GLfloat> BuildUnitPositiveX(int subdivision)
{
	const float DEG2RAD = acos(-1) / 180.0f;

	std::vector<GLfloat> vertices;
	float n1[3];        // normal of longitudinal plane rotating along Y-axis
	float n2[3];        // normal of latitudinal plane rotating along Z-axis
	float v[3];         // direction vector intersecting 2 planes, n1 x n2
	float a1;           // longitudinal angle along Y-axis
	float a2;           // latitudinal angle along Z-axis

	// compute the number of vertices per row, 2^n + 1
	int pointsPerRow = (int)pow(2, subdivision) + 1;

	// rotate latitudinal plane from 45 to -45 degrees along Z-axis (top-to-bottom)
	for (unsigned int i = 0; i < pointsPerRow; ++i)
	{
		// normal for latitudinal plane
		// if latitude angle is 0, then normal vector of latitude plane is n2=(0,1,0)
		// therefore, it is rotating (0,1,0) vector by latitude angle a2
		a2 = DEG2RAD * (45.0f - 90.0f * i / (pointsPerRow - 1));
		n2[0] = -sin(a2);
		n2[1] = cos(a2);
		n2[2] = 0;

		// rotate longitudinal plane from -45 to 45 along Y-axis (left-to-right)
		for (unsigned int j = 0; j < pointsPerRow; ++j)
		{
			// normal for longitudinal plane
			// if longitude angle is 0, then normal vector of longitude is n1=(0,0,-1)
			// therefore, it is rotating (0,0,-1) vector by longitude angle a1
			a1 = DEG2RAD * (-45.0f + 90.0f * j / (pointsPerRow - 1));
			n1[0] = -sin(a1);
			n1[1] = 0;
			n1[2] = -cos(a1);

			// find direction vector of intersected line, n1 x n2
			v[0] = n1[1] * n2[2] - n1[2] * n2[1];
			v[1] = n1[2] * n2[0] - n1[0] * n2[2];
			v[2] = n1[0] * n2[1] - n1[1] * n2[0];

			// normalize direction vector
			float scale = 1 / sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
			v[0] *= scale;
			v[1] *= scale;
			v[2] *= scale;

			// add a vertex into array
			vertices.push_back(v[0]);
			vertices.push_back(v[1]);
			vertices.push_back(v[2]);
		}
	}

	return vertices;
};
std::tuple<std::vector<GLfloat>, std::vector<GLuint>> BuildSphere()
{
	std::vector<GLfloat> Vertices;
	std::vector<GLuint> Indices;
	// Generate unit-length vertices in the +X face
	std::vector<float> UnitVertices = BuildUnitPositiveX(3);
	int VertexCountPerRow = (unsigned int)pow(2, 3) + 1;
	int VertexCountPerFace = VertexCountPerRow * VertexCountPerRow;
	float x, y, z, s, t;
	int k = 0, k1, k2;
	int radius = 2;
	unsigned int StartIndex;

	// Issue with rendering multiple faces: I believe we're not indexing correctly after each face, find out a way to properly index after each face
	// ALSO try to automate it, this is pretty ugly, 3 for loops? seriously? there are gonna be 6...? there HAS to be a way to efficiently run this.


	// Build +X face
	for (unsigned int i = 0; i < VertexCountPerRow; ++i)
	{
		k1 = i * VertexCountPerRow;     // index for current row
		k2 = k1 + VertexCountPerRow;    // index for next row
		t = (float)i / (VertexCountPerRow - 1);

		for (unsigned int j = 0; j < VertexCountPerRow; ++j, k += 3, ++k1, ++k2)
		{
			x = UnitVertices[k];
			y = UnitVertices[k + 1];
			z = UnitVertices[k + 2];
			s = (float)j / (VertexCountPerRow - 1);
			// Vertex data
			Vertices.push_back(x * radius);
			Vertices.push_back(y * radius);
			Vertices.push_back(z * radius);
			// Add indices
			if (i < (VertexCountPerRow - 1) && j < (VertexCountPerRow - 1))
			{
				Indices.push_back(k1);
				Indices.push_back(k2);
				Indices.push_back(k1 + 1);

				Indices.push_back(k1 + 1);
				Indices.push_back(k2);
				Indices.push_back(k2 + 1);
			}
		}
	}
	// Build -X face
	StartIndex = Vertices.size() / 3;
	int VertexSize = (int)Vertices.size();
	int IndexSize = (int)Indices.size();
	for (int i = 0, j = 0; i < VertexSize; i += 3, j += 2)
	{
		// Vertex data
		Vertices.push_back(-Vertices[i]);
		Vertices.push_back(Vertices[i + 1]);
		Vertices.push_back(-Vertices[i + 2]);
	}
	for (int i = 0; i < IndexSize; ++i)
	{
		Indices.push_back(StartIndex + Indices[i]);
	}

	// build +Y face by swapping x=>y, y=>-z, z=>-x
	StartIndex = Vertices.size() / 3;
	for (int i = 0, j = 0; i < VertexSize; i += 3, j += 2)
	{
		Vertices.push_back(-Vertices[i + 2]);
		Vertices.push_back(Vertices[i]);
		Vertices.push_back(-Vertices[i + 1]);
	}
	for (int i = 0; i < IndexSize; ++i)
	{
		Indices.push_back(StartIndex + Indices[i]);
	}


	// build -Y face by swapping x=>-y, y=>z, z=>-x
	StartIndex = Vertices.size() / 3;
	for (int i = 0, j = 0; i < VertexSize; i += 3, j += 2)
	{
		Vertices.push_back(-Vertices[i + 2]);
		Vertices.push_back(-Vertices[i]);
		Vertices.push_back(Vertices[i + 1]);
	}
	for (int i = 0; i < IndexSize; ++i)
	{
		Indices.push_back(StartIndex + Indices[i]);
	}

	// build +Z face by swapping x=>z, z=>-x
	StartIndex = Vertices.size() / 3;
	for (int i = 0, j = 0; i < VertexSize; i += 3, j += 2)
	{
		Vertices.push_back(-Vertices[i + 2]);
		Vertices.push_back(Vertices[i + 1]);
		Vertices.push_back(Vertices[i]);
	}
	for (int i = 0; i < IndexSize; ++i)
	{
		Indices.push_back(StartIndex + Indices[i]);
	}

	// build -Z face by swapping x=>-z, z=>x
	StartIndex = Vertices.size() / 3;
	for (int i = 0, j = 0; i < VertexSize; i += 3, j += 2)
	{
		Vertices.push_back(Vertices[i + 2]);
		Vertices.push_back(Vertices[i + 1]);
		Vertices.push_back(-Vertices[i]);
	}
	for (int i = 0; i < IndexSize; ++i)
	{
		Indices.push_back(StartIndex + Indices[i]);
	}

	/*for (unsigned int i = 0; i < VertexCountPerRow; ++i)
	{
		k1 = i * VertexCountPerRow;     // index for current row
		k2 = k1 + VertexCountPerRow;    // index for next row
		t = (float)i / (VertexCountPerRow - 1);

		for (unsigned int j = 0; j < VertexCountPerRow; ++j, k += 3, ++k1, ++k2)
		{
			x = -unitVertices[k];   // negate x
			y = unitVertices[k + 1];
			z = -unitVertices[k + 2];  // negate z
			s = (float)j / (VertexCountPerRow - 1);
			// Vertex data
			Vertices.push_back(-x * radius);
			Vertices.push_back(y * radius);
			Vertices.push_back(-z * radius);
			// Add indices
			if (i < (VertexCountPerRow - 1) && j < (VertexCountPerRow - 1))
			{
				Indices.push_back(k1);
				Indices.push_back(k2);
				Indices.push_back(k1 - 1);  // adjust the index for the -X face

				Indices.push_back(k1 - 1);  // adjust the index for the -X face
				Indices.push_back(k2);
				Indices.push_back(k2 - 1);
			}
		}
	}*/

	// Build +Y face
	/*for (unsigned int i = 0; i < VertexCountPerRow; ++i)
	{
		k1 = i * VertexCountPerRow;           // index for current row
		k2 = k1 + VertexCountPerRow;          // index for next row
		t = (float)i / (VertexCountPerRow - 1);

		for (unsigned int j = 0; j < VertexCountPerRow; ++j, k += 3, ++k1, ++k2)
		{
			x = -unitVertices[k + 1];         // swap x and y
			y = -unitVertices[k];             // negate y
			z = unitVertices[k + 2];          // swap z and y
			s = (float)j / (VertexCountPerRow - 1);
			// Vertex data
			Vertices.push_back(x * radius);
			Vertices.push_back(y * radius);
			Vertices.push_back(z * radius);
			// Add indices
			if (i < (VertexCountPerRow - 1) && j < (VertexCountPerRow - 1))
			{
				Indices.push_back(k1);
				Indices.push_back(k2);
				Indices.push_back(k1 + 1);

				Indices.push_back(k1 + 1);
				Indices.push_back(k2);
				Indices.push_back(k2 + 1);
			}
		}
	}*/

	return std::make_tuple(Vertices, Indices);
}

Object::Object(Shape shape, glm::vec3 pos, glm::vec3 size, glm::vec3 color, Camera& cam)
{
	Position = pos;
	ObjectShape = shape;
	Size = size;
	Color = color;

	std::vector<GLfloat> PackedVertices = ShapeData.at(ObjectShape).vertices;
	std::vector<GLuint> PackedIndices = ShapeData.at(ObjectShape).indices;

	if (ObjectShape == Shape::Sphere)
	{
		//glDisable(GL_CULL_FACE);
		std::tuple<std::vector<GLfloat>, std::vector<GLuint>> Results = BuildSphere();
		PackedVertices = std::get<0>(Results);
		PackedIndices = std::get<1>(Results);
	};

	/*
	const int VerticeSize = static_cast<int>(PackedVertices.size());
	Edges.resize(PackedVertices.size()/3, nullptr);
	Faces.resize(((PackedVertices.size()/3)/3), nullptr);
	//////std::cout << VerticeSize << " And " << ((PackedVertices.size() / 3) * (sizeof(float) * 3)) << std::endl;
	//const float NewSize = (VerticeSize * 2);
	//PackedVertices.resize(NewSize);
	

	// For getting half edges & faces
	Face* LastFace = nullptr;
	for (int i = 0; i < PackedVertices.size()/3; i++)
	{
		int Offset = 3;
		int Index = i * Offset;
		int Index1 = i + 1 * Offset;
		int Index2 = i + 2 * Offset;


		//////std::cout << ":::::|" << Index << "|:::::" << std::endl;

		float X = PackedVertices[Index];
		float Y = PackedVertices[Index + 1];
		float Z = PackedVertices[Index + 2];

		glm::vec3 v0(X, Y, Z);

		HalfEdge* HE = new HalfEdge(v0, glm::vec3(0.0f), LastFace, PackedIndices[i]);
		if (IsMultiple(i, 3) || i == 0)
		{
			
			Face* CurrentFace = new Face(nullptr);
			CurrentFace->Edge = HE;
			Faces[i/3] = CurrentFace;
		}
		Edges[i] = HE;
		

	}

	// To set the next vectors for the half-edges
	for (int i = 0; i < PackedVertices.size()/3; i++) {
		if (IsMultiple(i, 3) && i != 0)
			Edges[i]->Next = Edges[i - 2];
		else
			Edges[i]->Next = Edges[i + 1];		
	}

	*/

	// Indices method
	/*
	const int VerticeSize = static_cast<int>(PackedVertices.size());
	Edges.resize(PackedIndices.size(), nullptr);
	Faces.resize((PackedIndices.size()/3), nullptr);
	//////std::cout << VerticeSize << " And " << ((PackedVertices.size() / 3) * (sizeof(float) * 3)) << std::endl;
	//const float NewSize = (VerticeSize * 2);
	//PackedVertices.resize(NewSize);
	

	// For getting half edges & faces
	Face* LastFace = nullptr;
	for (int i = 0; i < PackedIndices.size(); i++)
	{
		int Offset = 3;
		int Index = PackedIndices[i] * Offset;
		int Index1 = PackedIndices[i + 1] * Offset;
		int Index2 = PackedIndices[i + 2] * Offset;


		//////std::cout << ":::::|" << Index << "|:::::" << std::endl;

		float X = PackedVertices[Index];
		float Y = PackedVertices[Index + 1];
		float Z = PackedVertices[Index + 2];

		glm::vec3 v0(X, Y, Z);

		HalfEdge* HE = new HalfEdge(v0, glm::vec3(0.0f), LastFace, PackedIndices[i]);
		if (IsMultiple(i, 3) || i == 0)
		{
			
			Face* CurrentFace = new Face(nullptr);
			CurrentFace->Edge = HE;
			Faces[i/3] = CurrentFace;
		}
		Edges[i] = HE;
		

	}

	// To set the next vectors for the half-edges
	for (int i = 0; i < PackedIndices.size(); i++) {
		if (IsMultiple(i, 3) && i != 0)
			Edges[i]->Next = Edges[i - 2];
		else
			Edges[i]->Next = Edges[i + 1];		
	}
	*/

	// Vertices method
	/*
	const int VerticeSize = static_cast<int>(PackedVertices.size());
	Edges.resize(PackedVertices.size()/3, nullptr);
	Faces.resize(((PackedVertices.size()/3)/3), nullptr);
	//////std::cout << VerticeSize << " And " << ((PackedVertices.size() / 3) * (sizeof(float) * 3)) << std::endl;
	//const float NewSize = (VerticeSize * 2);
	//PackedVertices.resize(NewSize);
	

	// For getting half edges & faces
	Face* LastFace = nullptr;
	for (int i = 0; i < PackedVertices.size()/3; i++)
	{
		int Offset = 3;
		int Index = i * Offset;
		int Index1 = i + 1 * Offset;
		int Index2 = i + 2 * Offset;


		//////std::cout << ":::::|" << Index << "|:::::" << std::endl;

		float X = PackedVertices[Index];
		float Y = PackedVertices[Index + 1];
		float Z = PackedVertices[Index + 2];

		glm::vec3 v0(X, Y, Z);

		HalfEdge* HE = new HalfEdge(v0, glm::vec3(0.0f), LastFace, i);
		if (IsMultiple(i, 3) || i == 0)
		{
			
			Face* CurrentFace = new Face(nullptr);
			CurrentFace->Edge = HE;
			Faces[i/3] = CurrentFace;
		}
		Edges[i] = HE;
		

	}

	// To set the next vectors for the half-edges
	for (int i = 0; i < PackedVertices.size()/3; i++) {
		if (IsMultiple(i, 3) && i != 0)
			Edges[i]->Next = Edges[i - 2];
		else
			Edges[i]->Next = Edges[i + 1];		
	}

	*/

	const int VerticeSize = static_cast<int>(PackedVertices.size());
	Edges.resize(PackedIndices.size(), nullptr);
	Faces.resize((PackedIndices.size() / 3), nullptr);
	//////std::cout << VerticeSize << " And " << ((PackedVertices.size() / 3) * (sizeof(float) * 3)) << std::endl;
	//const float NewSize = (VerticeSize * 2);
	//PackedVertices.resize(NewSize);

	// For creating vertices
	std::vector<Vertice*> MeshVertices;
	MeshVertices.resize(PackedVertices.size() / 3);
	for (int i = 2; i < PackedVertices.size()/3; i+=3)
	{
		// TODO: Calculate Surface Area here.
		
		int Index = (i - 2) * 3;
		int Index2 = (i - 1) * 3;
		int Index3 = (i) * 3;
		glm::vec3 v0(PackedVertices[Index], PackedVertices[Index + 1], PackedVertices[Index + 2]);
		glm::vec3 v1(PackedVertices[Index2], PackedVertices[Index2 + 1], PackedVertices[Index2 + 2]);
		glm::vec3 v2(PackedVertices[Index3], PackedVertices[Index3 + 1], PackedVertices[Index3 + 2]);

		float a = glm::length(v0 - v1);
		float b = glm::length(v1 - v2);
		float c = glm::length(v2 - v1);

		float s = (a + b + c) / 2.0f;

		float area = sqrt(s * (s - a) * (s - b) * (s - c));
		SurfaceArea += area;
		
		MeshVertices[i] = new Vertice(v0, i-2);
		MeshVertices[i] = new Vertice(v1, i-1);
		MeshVertices[i] = new Vertice(v2, i);
	}



	// For getting half edges & faces
	Face* LastFace = nullptr;

	//std::vector<GLfloat> TrueVertices;
	//TrueVertices.resize(PackedIndices.size()*3*3);
	// Was for calculating half edges, now completely broken -_-
	/*for (int i = 0; i < PackedIndices.size(); i++)
	{
		int Offset = 3;
		//int Index = PackedIndices[i] * Offset;
		int Index = i * Offset;

		//////std::cout << ":::::|" << Index << "|:::::" << std::endl;

		float X = PackedVertices[Index];
		float Y = PackedVertices[Index + 1];
		float Z = PackedVertices[Index + 2];

		/*TrueVertices[i * 3] = X;
		TrueVertices[i*3+1] = Y;
		TrueVertices[i*3+2] = Z;
		
		std::vector<GLfloat> RGB = { Color.x, Color.y, Color.z };

		TrueVertices[i*6 + 3] = RGB[0];
		TrueVertices[i*6 + 4] = RGB[1];
		TrueVertices[i*6 + 5] = RGB[2];
		

		glm::vec3 v0(X, Y, Z);

		//Vertice Vertex(v0);

		////std::cout << PackedIndices[i] << ":::" << MeshVertices[PackedIndices[i]] << std::endl;
		HalfEdge* HE = new HalfEdge(*MeshVertices[PackedIndices[i]], glm::vec3(0.0f), LastFace, i);
		if (IsMultiple(i, 3) || i == 0)
		{

			Face* CurrentFace = new Face(nullptr);
			CurrentFace->Edge = HE;
			CurrentFace->Index = i / 3;
			LastFace = CurrentFace;
			HE->CurrentFace = LastFace;
			Faces[i / 3] = CurrentFace;
		}
		Edges[i] = HE;

	}; */

	/*for (int x = 0; x < PackedIndices.size(); x++)
	{
		int xind = x * 6;
		std::cout << TrueVertices[xind] << ',' << TrueVertices[xind + 1] << ',' << TrueVertices[xind + 2] << TrueVertices[xind + 3] << ',' << TrueVertices[xind + 4] << ',' << TrueVertices[xind + 5] << '\n';
	}
	*/

	//std::cout << "|||||||||||||||\n";

	/*// To set the next & prev vectors for the half-edges
	for (int i = 0; i < PackedIndices.size(); i++) {
		if (IsMultiple(i + 1, 3) && i != 0)
		{
			Edges[i]->Next = Edges[i - 2];
			Edges[i]->Prev = Edges[i + 2];
		}
		else if (i == 0)
		{
			Edges[i]->Next = Edges[i + 1];
			Edges[i]->Prev = Edges[i + 2];
		}
		else
		{
			Edges[i]->Next = Edges[i + 1];
			Edges[i]->Prev = Edges[i - 1];
		}
			
	}*/
	// Half edge stuff as well.
	
	// To assign pre-boundary edges
	//AssignNextPrevEdges(Edges, PackedIndices.size());
	// Assign twin Half-Edges & Make boundary half edges
	//AssignHalfEdges(Edges);
	// To assign boundary edges
	//AssignNextPrevEdges(Edges, Edges.size());
	/*HalfEdge* HE1 = new HalfEdge(v1, glm::vec3(0.0f), CurrentFace, PackedIndices[i + 1]);
	HalfEdge* HE2 = new HalfEdge(v2, glm::vec3(0.0f), CurrentFace, PackedIndices[i + 2]);



	////std::cout << PackedIndices[i] << "," << PackedIndices[i + 1] << "," << PackedIndices[i + 2] << std::endl;
	////std::cout << i / 3 << ":::" << CurrentFace << " && " << CurrentFace->Edge->Index << std::endl;

	HE->Next = HE1;
	HE1->Next = HE2;
	HE2->Next = HE;


	Edges[i + 1] = HE1;
	Edges[i + 2] = HE2;*/


	int InsertionIndex = 0;
	
	/*
	for (int i = 0; i < VerticeSize/3; i += 3) 
	{
		Face* CurrentFace = new Face(nullptr);
		int Index = i * 3;
		HalfEdge* HE = new HalfEdge(glm::vec3(PackedVertices[Index], PackedVertices[Index + 1], PackedVertices[Index + 2]), glm::vec3(0.0f), CurrentFace, i);
		HalfEdge* HE1 = new HalfEdge(glm::vec3(PackedVertices[Index], PackedVertices[Index + 1], PackedVertices[Index + 2]), glm::vec3(0.0f), CurrentFace, i + 1);
		HalfEdge* HE2 = new HalfEdge(glm::vec3(PackedVertices[Index], PackedVertices[Index + 1], PackedVertices[Index +2]), glm::vec3(0.0f), CurrentFace, i + 2);

		CurrentFace->Edge = HE;
		CurrentFace->Index = i / 3;
		Faces[i / 3] = CurrentFace;

		HE->Next = HE1;
		HE1->Next = HE2;
		HE2->Next = HE;

		Edges[i] = HE;
		Edges[i + 1] = HE1;
		Edges[i + 2] = HE2;

	}
	*/

	// To add RGB to the end of each vertice data for OpenGL
	for (int i = 3; i < VerticeSize + 3; i += 3) {
		// Insert RGB values after the XYZ values
		std::vector<GLfloat> RGB = { Color.x, Color.y, Color.z };

		
		// Calculate the insertion position
		std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + i + InsertionIndex;
		//////std::cout << PackedVertices[i+InsertionIndex] << std::endl;
		// Insert RGB values at the insertion position
		PackedVertices.insert(InsertPos, RGB.begin(), RGB.end());

		// Update the insertion index for the next iteration
		

		InsertionIndex += 3;
		/*if ((i + 3) + 9 <= (VerticeSize + InsertionIndex)) {
			
			
		}
		//////std::cout << i << "," << PackedVertices.at(i-1) << std::endl;*/
		
	};

	/*
	for (int i = 0; i < PackedIndices.size(); i += 1)
	{

		int Index = PackedIndices[i] * 6;

		float X = PackedVertices[Index];
		float Y = PackedVertices[Index + 1];
		float Z = PackedVertices[Index + 2];

		//int Index2 = PackedIndices[i + 1];
		//int Index3 = PackedIndices[i + 2];

		////std::cout << X << "," << Y << "," << Z << std::endl;
		glm::vec3 v0(X, Y, Z);



	}
	*/
	 

	InsertionIndex = 6;
	// The goal here is to get 3 indices at a time, and then derive the normal between all 3 and set the vertices normal to that
	// Gets the normals of the indices set

	// Calculating normals
	std::map<int, glm::vec3> Normals;
	for (int i = 0; i < PackedIndices.size(); i += 3)
	{
		int Offset = 6;
		int Index = PackedIndices[i] * Offset;
		int Index1 = PackedIndices[i+1] * Offset;
		int Index2 = PackedIndices[i+2] * Offset;
		

		//////std::cout << ":::::|" << Index << "|:::::" << std::endl;

		float X = PackedVertices[Index];
		float Y = PackedVertices[Index + 1];
		float Z = PackedVertices[Index + 2];

		float X1 = PackedVertices[Index1];
		float Y1 = PackedVertices[Index1 + 1];
		float Z1 = PackedVertices[Index1 + 2];

		float X2 = PackedVertices[Index2];
		float Y2 = PackedVertices[Index2 + 1];
		float Z2 = PackedVertices[Index2 + 2];

		//int Index2 = PackedIndices[i + 1];
		//int Index3 = PackedIndices[i + 2];


		/*////std::cout << X1 << "," << Y1 << "," << Z1 << std::endl;
		////std::cout << X2 << "," << Y2 << "," << Z2 << std::endl << std::endl;*/
		
		glm::vec3 v0(X, Y, Z);
		glm::vec3 v1(X1, Y1, Z1);
		glm::vec3 v2(X2, Y2, Z2);

		glm::vec3 Edge1 = v1 - v0;
		glm::vec3 Edge2 = v2 - v0;
		glm::vec3 Normal = glm::normalize(glm::cross(Edge1, Edge2));
		//std::vector<GLfloat> NormalArray = { Normal.x, Normal.y, Normal.z };

		Normals[Index/Offset] += Normal;
		Normals[Index1/Offset] += Normal;
		Normals[Index2/Offset] += Normal;

		// Compare to see if all 3 vertices are unique and dont already exist, if so create face otherwise skip
		
		// Figure out how to prevent looping? There is looping going on? We go over values in the indices list and ultimately create clones, so let's go ahead and make a loop
		// Dedicated to creating half edges and faces!
		// int FaceIndex = (VerticeSize / 3) / i;
		
		//Figure out how to efficiently index faces and edges while looping, without cloning vertices!

		/*
			
		Face* CurrentFace = Faces[i];
		HalfEdge* Half_Edge = Edges[Index] ? Edges[Index] :new HalfEdge(v0, Normal, CurrentFace, i);
		HalfEdge* Half_Edge1 = Edges[Index1] ? Edges[Index1] : new HalfEdge(v1, Normal, CurrentFace, i + 1);
		HalfEdge* Half_Edge2 = Edges[Index2] ? Edges[Index2] : new HalfEdge(v2, Normal, CurrentFace, i + 2);

		CurrentFace->Edge = Half_Edge;
		CurrentFace->Index = i;

		Half_Edge->Next = Half_Edge1;
		Half_Edge1->Next = Half_Edge2;
		Half_Edge2->Next = Half_Edge;


		if (!Edges[Index / 6])
		{
			Edges[Index / 6] = Half_Edge;
		}

		if (!Edges[Index1 / 6])
		{
			Edges[Index1 / 6] = Half_Edge1;
		}

		if (!Edges[Index2 / 6])
		{
			Edges[Index2 / 6] = Half_Edge2;
		}
		
		*/

		/*Face* FacePtr = new Face(nullptr);
		HalfEdge* Half_Edge = Edges[Index/6] ? Edges[Index/6] : new HalfEdge(v0, Normal, FacePtr, i);
		HalfEdge* Half_Edge1 = Edges[Index1/6] ? Edges[Index1/6] : new HalfEdge(v1, Normal, FacePtr, i + 1);
		HalfEdge* Half_Edge2 = Edges[Index2/6] ? Edges[Index2/6] : new HalfEdge(v2, Normal, FacePtr, i + 2);


		FacePtr->Edge = Half_Edge;
		FacePtr->Index = i;

		Half_Edge->Next = Half_Edge1;
		Half_Edge1->Next = Half_Edge2;
		Half_Edge2->Next = Half_Edge;

		if (!Faces[Index / 6])
		{
			Faces[Index / 6] = FacePtr;
		}
		if (!Edges[Index/6])
		{
			Edges[Index/6] = Half_Edge;
		}

		if (!Edges[Index1/6])
		{
			Edges[Index1/6] = Half_Edge1;
		}

		if (!Edges[Index2/6])
		{
			Edges[Index2/6] = Half_Edge2;
		}*/

		/*std::vector<HalfEdge*> CurrentEdges = {Half_Edge,Half_Edge1,Half_Edge2};
		
		for (int j = 0; j < 3; j++)
		{
			HalfEdge* CurrentEdge = CurrentEdges[j];
			int EdgeIndex = (PackedIndices[i + j]);
			//////std::cout << EdgeIndex << std::endl;
			if (j == 0 && (Edges.at(EdgeIndex) == nullptr))
			{
				Faces.push_back(FacePtr);
				CurrentEdge->Next = CurrentEdges[j + 1];
				Edges[EdgeIndex] = CurrentEdge;
			}
			else if (Edges.at(EdgeIndex) == nullptr)
			{
				CurrentEdge->Next = (j < 2) ? CurrentEdges[j + 1] : CurrentEdges[0];
				Edges[EdgeIndex] = CurrentEdge;
			}
		}*/

		/*for (int j = 0; j < 3; j++)
		{
			HalfEdge* CurrentEdge = CurrentEdges[j];
			int vertexIndex = i + j;

			if (j == 0 && (Edges.at(vertexIndex) == nullptr))
			{
				Faces.push_back(FacePtr);
				CurrentEdge->Next = CurrentEdges[j + 1];
				Edges.insert(Edges.begin() + vertexIndex, CurrentEdge);
			}
			else if (Edges.at(vertexIndex) == nullptr)
			{
				CurrentEdge->Next = (j < 2) ? CurrentEdges[j + 1] : CurrentEdges[0];
				Edges.insert(Edges.begin() + vertexIndex, CurrentEdge);
			}
		}*/

		/*
		////std::cout << Normal.x << "," << Normal.y << "," << Normal.z << std::endl;

		////std::cout << X << "," << Y << "," << Z << std::endl;
		////std::cout << X1 << "," << Y1 << "," << Z1 << std::endl;
		////std::cout << X2 << "," << Y2 << "," << Z2 << std::endl << std::endl;
		*/
		
		/*////std::cout << Normal.x << "," << Normal.y << "," << Normal.z << " being inserted at " << PackedVertices[Index + 3] << "," << PackedVertices[Index + 4] << "," << PackedVertices[Index + 5] << std::endl;
		PackedVertices.insert(PackedVertices.begin() + Index + 6, NormalArray.begin(), NormalArray.end());
		PackedVertices.insert(PackedVertices.begin() + Index1 + 6, NormalArray.begin(), NormalArray.end());
		PackedVertices.insert(PackedVertices.begin() + Index2 + 6, NormalArray.begin(), NormalArray.end());
	
		InsertionIndex += 3;*/
		
		/*for (int x = 0; x < 3; x++)
		{
			
			IndexedVec3 Vec3 = IndexedVec3s.at(x);
			bool IndexFound = std::find(Added.begin(), Added.end(), Vec3.Index) != Added.end();
			if (!IndexFound)
			{
				Added.push_back(Vec3.Index);
				////std::cout << Vec3.Index << ":|:" << Vec3.Vec.x << "," << Vec3.Vec.y << "," << Vec3.Vec.z << std::endl;
				std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + Vec3.Index + 3;
				PackedVertices.insert(InsertPos, NormalArray.begin(), NormalArray.end());
			}
			
			
			//InsertionIndex += 3;
		}*/

		/*for (int x = 0; x < 3; x++)
		{
			IndexedVec3 Vec = IndexedVec3s.at(x);
			//////std::cout << Vec.Index << std::endl;

			std::vector<GLfloat>::iterator InsertPos = Finalized.begin() + (Vec.Index);
			glm::vec3 vec = Vec.Vec;
			std::vector<GLfloat> ConcatFloat;

			ConcatFloat.push_back(vec.x);
			ConcatFloat.push_back(vec.y);
			ConcatFloat.push_back(vec.z);

			ConcatFloat.push_back(Color.x);
			ConcatFloat.push_back(Color.y);
			ConcatFloat.push_back(Color.z);

			ConcatFloat.push_back(Normal.x);
			ConcatFloat.push_back(Normal.y);
			ConcatFloat.push_back(Normal.z);
			//////std::cout << "::" << (Vec.Index) << "::" << std::endl;
			for (int y = 0; y < 9; y++)
			{
				////std::cout << ConcatFloat.at(y) << ",";
			};

			////std::cout << std::endl;
			Finalized.insert(InsertPos, ConcatFloat.begin(), ConcatFloat.end());
			//InsertionIndex += 9;
			//Finalized.insert(InsertPos, vec.x + vec.y + vec.z + Color.x + Color.y + Color.z + Normal.x + Normal.y + Normal.z);
			//////std::cout << t + InsertionIndex << std::endl;
			//std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + t;

			/*bool IndexFound = std::find(Added.begin(), Added.end(), t) != Added.end();
			if (!IndexFound)
			{
				Added.push_back(t);
				int Insert = t + 6;
				////std::cout << std::endl << ":::" << PackedVertices[t] << "," << PackedVertices[t+1] << "," << PackedVertices[t+2] << ":::" << std::endl;
				std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + Insert;
				PackedVertices.insert(InsertPos, NormalArray.begin(), NormalArray.end());
				InsertionIndex += 3;
			}
		}*/
		
		//////std::cout << Insert << std::endl;
		// All very proof of concept, not full yet, and very crude to figure out how it works before we actually create the real logic
		
		
		
		
		// Use X to get the offset between the vertex data and then also use an initial offset to account for the RGB values as well
		// to push back the normal data and also don't forget insertion index to account for the newly added iterations of normals (which should be 3 values)
		// Another thing, I think you're going to have to make use of the values Index, Index1, & Index2 since they can be scattered at times, and not uniform
		// Then derive the actual location based on these variables and maybe even take into account i? I don't think so though.
		
		//InsertionIndex += 3;
		/*for (int x = 0; x < 3; x++)
		{
			bool IndexFound = std::find(Added.begin(), Added.end(), Index) != Added.end();
			if (!IndexFound)
			{
				Added.push_back(Index);
				//////std::cout << PackedVertices[Index+3 + InsertionIndex] << std::endl;
				std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + (Index + 3) + InsertionIndex;
				PackedVertices.insert(InsertPos, NormalArray.begin(), NormalArray.end());
				InsertionIndex += 3;
			};
		}*/

		
		//Index += InsertionIndex;
		//////std::cout << PackedVertices[Index + 3] << "," << PackedVertices[Index + 4] << "," << PackedVertices[Index + 5] << ",";
		//////std::cout << PackedVertices[Index + 6] << "," << PackedVertices[Index + 7] << "," << PackedVertices[Index + 8];
		//////std::cout << std::endl;
	}

	for (const auto& pair : Normals) {
		int index = pair.first;
		const glm::vec3& Normal = glm::normalize(pair.second);
		int Index = (index * 6) + InsertionIndex;
		std::vector<GLfloat> NormalArray = { Normal.x, Normal.y, Normal.z };
		PackedVertices.insert(PackedVertices.begin() + (Index), NormalArray.begin(), NormalArray.end());

		//////std::cout << index << " [index] glm::vec3 (" << Normal.x << ", " << Normal.y << ", " << Normal.z << ")" << std::endl;
		
		InsertionIndex += 3;
	}

	//std::vector<glm::vec3> AllVertices;
	
	/*for (HalfEdge*& Edge : Edges)
	{
		
		/*glm::vec3 Vector1 = Edge->Next->StartVertex - Edge->StartVertex;
		glm::vec3 Vector2 = -Edge->Next->StartVertex + Edge->StartVertex;
		glm::vec3 Vector3 = Edge->Next->Next->StartVertex - Edge->Next->StartVertex;
		
		float angle = glm::acos(glm::dot(glm::normalize(Vector1), glm::normalize(Vector2)));
		Edge->Angle = angle;

		glm::vec3 CrossProduct = glm::cross(Vector1, Vector3);
		float TriangleArea = 0.5f * glm::length(CrossProduct);
		float Weight = angle / (2.0f * TriangleArea);
		Edge->Weight = Weight;
		
		//AllVertices.push_back(Edge.StartVertex);
		glm::vec2 Difference = Edge->UV - Edge->Next->UV;
		Sum += Edge->Weight * cot(angle) * glm::vec2(Difference.y, -Difference.x); // Corrected formula
	}*/


	std::vector<GLfloat> CVertices = ShapeData.at(ObjectShape).vertices;
	std::vector<GLuint> CIndices = ShapeData.at(ObjectShape).indices;

	/*std::vector<GLfloat> TrueVertices;

	for (int i = 0; i < CIndices.size(); i++)
	{
		int Index = CIndices[i] * 3;
		GLfloat x = CVertices[Index];
		GLfloat y = CVertices[Index + 1];
		GLfloat z = CVertices[Index + 2];

		TrueVertices.push_back(x);
		TrueVertices.push_back(y);
		TrueVertices.push_back(z);
	}*/

	std::vector<GLfloat> UVCoordinates = ShapeData.at(ObjectShape).texcoords.size() != 0 ? ShapeData.at(ObjectShape).texcoords : CalculateTextureCoordinates((PackedVertices.size() / 9), CVertices, CIndices);

	// SOME UV CALCULATION FUNCTION??
	//std::cout << "Size:" << MeshVertices.size() << std::endl;
	/*std::vector<GLfloat> UVReal;
	UVReal.resize(MeshVertices.size() * 2);
	for (int i = 0; i < MeshVertices.size(); ++i) {
		glm::vec3 Point = MeshVertices[i]->Point;


		glm::vec2 uv;
		if (abs(Point.x) >= abs(Point.y) && abs(Point.x) >= abs(Point.z)) {
			uv = glm::vec2(Point.z, Point.y) / abs(Point.x);
		}
		else if (abs(Point.y) >= abs(Point.x) && abs(Point.y) >= abs(Point.z)) {
			uv = glm::vec2(Point.x, Point.z) / abs(Point.y);
		}
		else {
			uv = glm::vec2(Point.x, Point.y) / abs(Point.z);
		}

		// Adjust UVs based on the face of the cube
		if (Point.x > 0) {
			uv.x += 1.0f; // Right face
		}
		else if (Point.x < 0) {
			uv.x += 2.0f; // Left face
		}
		else if (Point.y > 0) {
			uv.x += 3.0f; // Top face
		}
		else if (Point.y < 0) {
			uv.x += 4.0f; // Bottom face
		}

		// Store UV coordinates
		UVReal[i * 2] = uv.x;
		UVReal[i * 2 + 1] = uv.y;
	}*/

	InsertionIndex = 0;

	/*for (int i = 9; i + InsertionIndex < (PackedVertices.size()); i += 9)
	{
		//int Index = PackedIndices[i];
		int Point = (i / (4.5)) - 1;
		//////std::cout << UVCoordinates[Point] << std::endl;
		std::vector<GLfloat> UV = { UVCoordinates[Point-1], UVCoordinates[Point] };

		int Location = (i)+InsertionIndex;
		std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + Location;

		PackedVertices.insert(InsertPos, UV.begin(), UV.end());
		InsertionIndex += 2;
	}*/

	
	for (int i = 0; i < ((VerticeSize / 3)); i++)
	{
		int Index = (i + 1) * 9;
		int CoordinateIndex = i*2;
		int Location = (Index)+InsertionIndex;
		std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + Location;


		//std::cout << i << ":::" << UVCoordinates[CoordinateIndex] << " & " << UVCoordinates[CoordinateIndex+1] << std::endl;

		std::vector<GLfloat> UV = { UVCoordinates[CoordinateIndex], UVCoordinates[CoordinateIndex+1] };
		PackedVertices.insert(InsertPos, UV.begin(), UV.end());
		InsertionIndex += 2;
	}

	/*for (int i = 0; i < ((VerticeSize / 3)); i++)
	{

		int Index = (i+1) * 9;
		int Location = (Index)+InsertionIndex;
		std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + Location;


		//////std::cout << i << ":::" << UVCoordinates[CoordinateIndex - 2] << " & " << UVCoordinates[CoordinateIndex - 1] << std::endl;

		std::vector<GLfloat> UV = { v->UV.x, v->UV.y };
		PackedVertices.insert(InsertPos, UV.begin(), UV.end());
		InsertionIndex += 2;
	}*/

	////std::cout << InsertionIndex / 2 << " Edges iterated!" << std::endl;

	/*for (int i = 9; i < (VerticeSize * 3); i += 9)
	{
		GLfloat X = PackedVertices[i + InsertionIndex - 9];
		GLfloat Y = PackedVertices[i + InsertionIndex - 8];
		GLfloat Z = PackedVertices[i + InsertionIndex - 7];

		GLfloat U = atan2(X, Y) / (2 * PI);
		GLfloat V = (asin(Z / sqrt(pow(X, 2) + pow(Y, 2) + pow(Z, 2))) / 2 * PI) + .5;

		std::vector<GLfloat> TextureCoords = { U,V };
		//////std::cout << U << "," << V << std::endl;
		// Calculate the insertion position
		std::vector<GLfloat>::iterator InsertPos = PackedVertices.begin() + i + InsertionIndex;
		//////std::cout << PackedVertices[i+InsertionIndex] << std::endl;
		// Insert RGB values at the insertion position
		PackedVertices.insert(InsertPos, TextureCoords.begin(), TextureCoords.end());

		InsertionIndex += 2;
	};*/
	
	/*for (int i = 0; i < VerticeSize * 3; i += 11)
	{
		for (int x = 0; x < 11; x++)
		{
			////std::cout << PackedVertices[i + x] << ",";
		}
		////std::cout << std::endl;
	}*/

	/*for (int i = 0; i < Normals.size(); i += 3)
	{
		for (int x = 0; x < 3; x++)
		{
			////std::cout << Normals[i + x] << ",";
		}
		////std::cout << std::endl;
	}*/
	

	/*
		////std::cout << "||||||||||||||||||||||" << std::endl;
	*/
	/*for (int i = 0; i < VerticeSize * 3; i += 9)
	{
		for (int x = 0; x < 9; x++)
		{
			////std::cout << PackedVertices[i + x] << ",";
		}
		////std::cout << std::endl;
	}*/

	/*for (int l = 0; l < VerticesSize; l += 9)
	{
		for (int x = 0; x < 9; x++)
		{
			////std::cout << PackedVertices[l + x] << ",";
		}
		////std::cout << std::endl;
	}*/

	/*for (int x = 0; x < VerticeSize; x++)
	{
		if (x % 2 == 0)
		{
			float X = PackedVertices[x - 2];
			float Y = PackedVertices[x - 1];
			float Z = PackedVertices[x];

		}
	}*/

	
	
	// Heap assigning so we don't go out of scope!
	GLfloat* Vertices = new GLfloat[PackedVertices.size()];
	std::copy(PackedVertices.begin(), PackedVertices.end(), Vertices);
	GLuint* Indices = new GLuint[PackedIndices.size()];
	std::copy(PackedIndices.begin(), PackedIndices.end(), Indices); // Get pointer to underlying data


	Object::ShaderProgram = std::make_unique<Shader>("Shaders\\Custom.vert", "Shaders\\Custom.frag");
	Object::Cam = &cam;

	Object::Vertices = Vertices;
	Object::Indices = Indices;

	VerticesSize = PackedVertices.size() * sizeof(GLfloat);
	IndicesSize = PackedIndices.size() * sizeof(GLuint);

	Object::Transform(Position, Rotation);
	Object::Mass = Object::Static ? std::numeric_limits<float>::infinity() : CalculateVolume(Object::ReturnTransformedVertices(), IndicesArrayToVector(Object::Indices, Object::IndicesSize));

	vao = std::make_unique<VAO>();
	vao->Bind();

	vbo = std::make_unique<VBO>(Object::Vertices, VerticesSize);
	ebo = std::make_unique<EBO>(Object::Indices, IndicesSize);

	vao->LinkAttrib(*vbo, 0, 3, GL_FLOAT, 11 * sizeof(float), (void*)0);
	vao->LinkAttrib(*vbo, 1, 3, GL_FLOAT, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	vao->LinkAttrib(*vbo, 2, 3, GL_FLOAT, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	vao->LinkAttrib(*vbo, 3, 2, GL_FLOAT, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	//vao->LinkAttrib(*vbo, 2, 3, GL_FLOAT, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	//VAO1.LinkAttrib(VBO1, 3, 3, GL_FLOAT, 11 * sizeof(float), (void*)(8 * sizeof(float)));
	vao->Unbind();
	vbo->Unbind();
	ebo->Unbind();

	Objects.push_back(this);
}

void Object::Destroy()
{
	std::cout << "Destroyed?\n";
	ShaderProgram->Release();
	vao->Release();
	vbo->Release();
	ebo->Release();
}

void Object::Transform(glm::vec3 pos, glm::vec3 rot)
{
	Position + pos;
	Rotation += rot;
}

glm::vec3 Gravity(0.0f, -9.81f, 0.0f);
float AirResistance = 1;
float DragCoefficient = 0.0f;

void Object::Update(float DeltaTime)
{
	if (!Static) {

		// Gravity
		
		float Mass = this->Mass;
		glm::vec3 GravitationalForce = Mass * Gravity;
		glm::vec3 Acceleration = GravitationalForce / Mass;
		glm::vec3 Angular = this->AngularVelocity;

		float TerminalVelocity = glm::sqrt(2.0f * Mass * glm::length(Gravity) / SurfaceArea * DragCoefficient);
		
		this->Velocity += Acceleration * DeltaTime;
		this->Rotation += Angular;

		float Speed = glm::length(this->Velocity);
		
		/*if (Speed > TerminalVelocity)
		{
			// Scale down the velocity vector to match the terminal velocity
			this->Velocity *= TerminalVelocity / Speed;
		}*/
		//std::cout << this->Position.y << '\n';

		
		// Get the gravity coefficient above, then add it to below the position and then also add drag and that should really be it for the function, next is collision deteciton.

		// (this->Velocity * DeltaTime)
		if (glm::length(this->Velocity) > 0.0f) {
			glm::vec3 ResistanceForce = -glm::normalize(this->Velocity) * AirResistance * glm::length(this->Velocity);
			this->Velocity += (ResistanceForce / Mass) * DeltaTime; // Assuming Mass is available
			this->Position += (this->Velocity * DeltaTime);
		}
	}
}

//Object* can;

glm::mat3 EulerToRotationMatrix(const glm::vec3& euler) {
	float cosPitch = cos(euler.x);
	float sinPitch = sin(euler.x);
	float cosYaw = cos(euler.y);
	float sinYaw = sin(euler.y);
	float cosRoll = cos(euler.z);
	float sinRoll = sin(euler.z);

	// Rotation matrix components
	float m11 = cosYaw * cosRoll;
	float m12 = cosYaw * sinRoll;
	float m13 = -sinYaw;
	float m21 = sinPitch * sinYaw * cosRoll - cosPitch * sinRoll;
	float m22 = sinPitch * sinYaw * sinRoll + cosPitch * cosRoll;
	float m23 = sinPitch * cosYaw;
	float m31 = cosPitch * sinYaw * cosRoll + sinPitch * sinRoll;
	float m32 = cosPitch * sinYaw * sinRoll - sinPitch * cosRoll;
	float m33 = cosPitch * cosYaw;

	return glm::mat3(m11, m12, m13, m21, m22, m23, m31, m32, m33);
}

glm::vec3 TransformToObjSpace(const glm::vec3& Point, const glm::vec3& ObjectPosition, const glm::vec3& Rotation) {
	// Translate the point by the negative of the object's position
	glm::mat3 ObjectOrientation = glm::mat3(glm::yawPitchRoll(Rotation.y, Rotation.x, Rotation.z));;

	// Apply rotation
	glm::vec3 RotatedCollisionPoint = ObjectOrientation * Point;

	// Apply translation
	glm::vec3 GlobalCollisionPoint = RotatedCollisionPoint + ObjectPosition;

	return GlobalCollisionPoint;
}


bool done = 0;

void Object::Draw()
{
	bool Textured = (ObjectTexture != nullptr);
	Cam->UpdateMatrix(45.0f, .01f, 100.0f);

	
	glBindBuffer(GL_ARRAY_BUFFER, vbo->ID);
	float NewColor[3] = {Color.x, Color.y, Color.z};
	//size_t Size = (VerticesSize / (sizeof(GLfloat) * 11));
	for (size_t i = 0; i < (VerticesSize / (sizeof(GLfloat) * 11)); i++)
	{
		size_t Offset = i * 11 + 3;
		
		glBufferSubData(GL_ARRAY_BUFFER, Offset * sizeof(GLfloat), 3 * sizeof(float), NewColor);
		
	};
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	ShaderProgram->Activate();
	if (Textured)
	{
		ObjectTexture->Bind();
	}

	glm::mat4 Model = glm::mat4(1.0f);
	Model = glm::translate(Model, Position);
	Model = glm::rotate(Model, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
	Model = glm::rotate(Model, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
	Model = glm::rotate(Model, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
	
	//this->ShaderProgram->Activate();
	glUniformMatrix4fv(glGetUniformLocation(ShaderProgram->ID, "model"), 1, GL_FALSE, glm::value_ptr(Model));
	glUniform3fv(glGetUniformLocation(ShaderProgram->ID, "Scale"), 1, glm::value_ptr(Object::Size));
	glUniform3f(glGetUniformLocation(ShaderProgram->ID, "CamPos"), Cam->Position.x, Cam->Position.y, Cam->Position.z);
	glUniform1f(glGetUniformLocation(ShaderProgram->ID, "Shininess"), Shininess);
	glUniform1i(glGetUniformLocation(ShaderProgram->ID, "Textured"), static_cast<int>(Textured));

	for (int i = 0; i < Lights.size(); i++)
	{
		Light* CurrentLight = Lights[i];
		glm::vec4 CurrenLightColor = CurrentLight->Color;
		glm::vec3 CurrentLightPos = CurrentLight->Position;

		glUniform1f(glGetUniformLocation(ShaderProgram->ID, "Brightness"), CurrentLight->Brightness);
		glUniform4f(glGetUniformLocation(ShaderProgram->ID, "LightColor"), CurrenLightColor.x, CurrenLightColor.y, CurrenLightColor.z, CurrenLightColor.w);
		glUniform3f(glGetUniformLocation(ShaderProgram->ID, "LightPos"), CurrentLightPos.x, CurrentLightPos.y, CurrentLightPos.z);
	}

	
	/*if (!can || this == can)
	{
		can = this;
		
	}*/
	
	


	Cam->Matrix(*Object::ShaderProgram, "CamMatrix");
	this->Update(1 / 60);
	vao->Bind();
	glDrawElements(GL_TRIANGLES, IndicesSize / sizeof(int), GL_UNSIGNED_INT, 0);

	for (Object* i : Objects)
	{
		for (Object* x : Objects)
		{
			if (i != x)
			{
				auto idata = (ShapeData.at(ObjectShape));
				auto xdata = (ShapeData.at(x->ObjectShape));
				if (i->VerticesSize >= (idata.vertices.size()/3) && x->VerticesSize >= (xdata.vertices.size() / 3))
					if (i->Indices != nullptr && x->Indices != nullptr)
					{
						//std::cout << i->Indices[0] << ',' << x->Indices[0] << std::endl;
						//CollisionData Return = Collider::SeparatingAxisTheorem(i->ReturnTransformedVertices(), IndicesArrayToVector(i->Indices, i->IndicesSize), x->ReturnTransformedVertices(), IndicesArrayToVector(x->Indices, x->IndicesSize));
						//CollisionData Return = Collider::GilbertJohnsonKeerthi(i->ReturnTransformedVertices(), x->ReturnTransformedVertices(), {i->Position, x->Position});
						CollisionData Return = Collider::GilbertJohnsonKeerthi(i, x);
						Simplex s = Return.SimplexInstance;

						bool Colliding = Return.Colliding;
						glm::vec3 CollisionPoint = glm::normalize(Return.Point);
						glm::vec3 CollisionNormal = Return.CollisionNormal;
						float Penetration = Return.Penetration;

						/*glm::vec3 CollisionPointA = TransformToObjSpace(CollisionPoint, i->Position, i->Rotation);
						if (Colliding && !done)
						{
							std::cout << CollisionPointA.x << ',' << CollisionPointA.y << ',' << CollisionPointA.z << '\n';
							Object* origin = new Object(Shape::Cube, CollisionPointA, glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(1.0f, 1.0f, 1.0f), *Cam);
							origin->Static = 1;
							done = 1;
						}*/
							
						
						// Debug info:
						/*if (done) break;
						std::cout << Points.size() << '\n';
						done = 1;
						Object* origin = new Object(Shape::Cube, glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(0.0f, 1.0f, 0.0f), *Cam);
						origin->Static = 1;
						
						//p0 = red, p1 = yellow, p2 = white, p3 = purple
						Object* p0 = new Object(Shape::Cube, Points[0], glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(1.0f, 0.0f, 0.0f), *Cam);
						p0->Static = 1;

						Object* p1 = new Object(Shape::Cube, Points[1], glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(1.0f, 1.0f, 0.0f), *Cam);
						p1->Static = 1;

						Object* p2 = new Object(Shape::Cube, Points[2], glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(1.0f, 1.0f, 1.0f), *Cam);
						p2->Static = 1;

						Object* p3 = new Object(Shape::Cube, Points[3], glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(1.0f, 0.0f, 1.0f), *Cam);
						p3->Static = 1;*/


						

						
						//glm::vec3 CollisionPoint = TransformToObjSpace(Return.CollisionNormal, i->Position, i->Rotation);
						
						//glm::vec3 CollisionPoint = Return.A;
						
						//glm::vec3 CollisionPoint = TransformToObjSpace(LocalPoint, i->Position, i->Rotation);
						//glm::vec3 CollisionPointA = TransformToObjSpace(std::get<0>(std::get<1>(Return)), i->Position, i->Rotation), CollisionPointB = TransformToObjSpace(std::get<1>(std::get<1>(Return)), x->Position, x->Rotation);
						/*
						if (glm::length(Return.CollisionNormal) != 0)
						{
							
							std::cout << Normal.x << ',' << Normal.y << ',' << Normal.z << '\n';
						}*/


						if (Colliding)
						{
							glm::vec3 RelativeVelocity = x->Velocity - i->Velocity + glm::cross(x->AngularVelocity, CollisionPoint) - glm::cross(i->AngularVelocity, CollisionPoint);

							// Calculate impulse magnitude
							glm::mat3 InertiaTensor1 = i->GetInertiaTensor();
							glm::mat3 InertiaTensor2 = x->GetInertiaTensor();

							// Experimental ImpulseMagnitude?

							float ImpulseMagnitude = glm::dot(-RelativeVelocity, CollisionNormal) / (1.0f / i->Mass + 1.0f / x->Mass +
								dot(glm::cross(glm::inverse(InertiaTensor1) * glm::cross(CollisionPoint, CollisionNormal), CollisionPoint) +
									glm::cross(glm::inverse(InertiaTensor2) * glm::cross(CollisionPoint, CollisionNormal), CollisionPoint), CollisionNormal));

							// Apply impulse to linear velocities
							i->Velocity -= ImpulseMagnitude * CollisionNormal / i->Mass;
							x->Velocity += ImpulseMagnitude * CollisionNormal / x->Mass;

							// Apply impulse to angular velocities
							i->AngularVelocity -= ImpulseMagnitude * glm::inverse(InertiaTensor1) * glm::cross(TransformToObjSpace(CollisionPoint, i->Position, i->Rotation), CollisionNormal);
							x->AngularVelocity += ImpulseMagnitude * glm::inverse(InertiaTensor2) * glm::cross(TransformToObjSpace(CollisionPoint, x->Position, x->Rotation), CollisionNormal);

							// Optionally, apply some restitution (bounce) to the velocities
							float restitution = 0.5f; // Example restitution coefficient
							i->Velocity *= restitution;
							x->Velocity *= restitution;

							// Optionally, resolve penetration
							glm::vec3 correction = CollisionNormal * Penetration;

							/*float Restitution = 0.5f;
							const float PenetrationSlop = Restitution / 15;

							glm::vec3 RelativeVelocity = x->Velocity - i->Velocity - glm::cross(x->AngularVelocity, CollisionPoint) + glm::cross(i->AngularVelocity, CollisionPoint);
							//glm::vec3 RelativeVelocity = x->Velocity - i->Velocity;
							float SeparatingVelocity = glm::dot(RelativeVelocity, Normal);

							float ImpulseMagnitude = -glm::dot(RelativeVelocity, Normal) / (1 / i->Mass + 1 / x->Mass);
							//float ImpulseScalar = -(1.0f + Restitution) * SeparatingVelocity; /// (1.0f / i->Mass + 1.0f / x->Mass);

							glm::mat3 InertiaTensor1 = i->GetInertiaTensor();
							glm::mat3 InertiaTensor2 = x->GetInertiaTensor();

							float TotalInverseMass = (1.0f / i->Mass) + (1.0f / x->Mass);
							glm::mat3 TotalInverseInertia = glm::inverse(InertiaTensor1) + glm::inverse(InertiaTensor2);
							glm::vec3 Impulse = (ImpulseMagnitude / TotalInverseMass) * Normal;

							i->Velocity -= ImpulseMagnitude / i->Mass * Normal;
							x->Velocity += ImpulseMagnitude / x->Mass * Normal;

							//glm::vec3 CPI = TransformToObjSpace(std::get<0>(Return), i->Position, i->Rotation);
							//glm::vec3 CPX = TransformToObjSpace(std::get<0>(Return), x->Position, x->Rotation);

							//std::cout << CollisionPoint.x << ',' << CollisionPoint.y << ',' << CollisionPoint.z << '\n';

							/*
							glm::vec3 r1 = CollisionPoint - i->Position;
							glm::vec3 r2 = CollisionPoint - x->Position;

							// R = theta(normalized unit vector) * R = angular * R;
							glm::vec3 Torque1 = glm::cross(r1, Impulse);
							glm::vec3 Torque2 = glm::cross(r2, Impulse);

							i->AngularVelocity += glm::inverse(InertiaTensor1) * Torque1;
							x->AngularVelocity += glm::inverse(InertiaTensor2) * Torque2;

							glm::vec3 Correction = Normal * (Penetration) / TotalInverseMass; */

							//i->Position -= Correction / i->Mass;
							//x->Position += Correction / x->Mass;
						}
						/*{
							glm::vec3 RelativeVelocity = i->Velocity - x->Velocity + glm::cross(i->AngularVelocity, CollisionPoint - i->Position) - glm::cross(x->AngularVelocity, CollisionPoint - x->Position);
							float ImpulseMagnitude = glm::dot(-RelativeVelocity, MinimumTranslationVector) / (1 / i->Mass + 1 / x->Mass);
							glm::vec3 Impulse = ImpulseMagnitude * MinimumTranslationVector;
							
							i->Velocity += Impulse / i->Mass;
							x->Velocity -= Impulse / x->Mass;

							glm::vec3 r1 = CollisionPoint - i->Position;
							glm::vec3 r2 = CollisionPoint - x->Position;
							glm::vec3 Torque1 = glm::cross(r1, Impulse);
							glm::vec3 Torque2 = glm::cross(r2, -Impulse);

							glm::mat3 InertiaTensor1;
							float Value = pow(i->Mass, 1);
							InertiaTensor1[0][0] = Value;
							InertiaTensor1[1][1] = Value;
							InertiaTensor1[2][2] = Value;

							glm::mat3 InertiaTensor2;
							float Value2 = pow(x->Mass, 1);
							InertiaTensor2[0][0] = Value2;
							InertiaTensor2[1][1] = Value2;
							InertiaTensor2[2][2] = Value2;

							i->AngularVelocity += glm::inverse(InertiaTensor1) * Torque1;
							x->AngularVelocity += glm::inverse(InertiaTensor2) * Torque2;
						}*/
						/*{
							float Restitution = 0.5f;
							const float PenetrationSlop = Restitution / 15;
							glm::vec3 Normal = glm::normalize(MinimumTranslationVector);
							float Penetration = glm::length(MinimumTranslationVector) - PenetrationSlop;

							glm::vec3 RelativeVelocity = x->Velocity - i->Velocity - glm::cross(x->AngularVelocity, CollisionPoint) + glm::cross(i->AngularVelocity, CollisionPoint);
							//glm::vec3 RelativeVelocity = x->Velocity - i->Velocity;
							float SeparatingVelocity = glm::dot(RelativeVelocity, Normal);

							float ImpulseMagnitude = -glm::dot(RelativeVelocity, Normal) / (1 / i->Mass + 1 / x->Mass);
							//float ImpulseScalar = -(1.0f + Restitution) * SeparatingVelocity; /// (1.0f / i->Mass + 1.0f / x->Mass);
							glm::mat3 InertiaTensor1;
							float Value = pow(i->Mass, 1);
							InertiaTensor1[0][0] = Value;
							InertiaTensor1[1][1] = Value;
							InertiaTensor1[2][2] = Value;

							glm::mat3 InertiaTensor2;
							float Value2 = pow(x->Mass, 1);
							InertiaTensor2[0][0] = Value2;
							InertiaTensor2[1][1] = Value2;
							InertiaTensor2[2][2] = Value2;

							float TotalInverseMass = (1.0f / i->Mass) + (1.0f / x->Mass);
							glm::mat3 TotalInverseInertia = glm::inverse(InertiaTensor1) + glm::inverse(InertiaTensor2);
							glm::vec3 Impulse = (ImpulseMagnitude / TotalInverseMass) * Normal;

							i->Velocity -= ImpulseMagnitude / i->Mass * Normal;
							x->Velocity += ImpulseMagnitude / x->Mass * Normal;

							glm::vec3 CPI = TransformToObjSpace(CollisionPoint, i->Position, i->Rotation);
							glm::vec3 CPX = TransformToObjSpace(CollisionPoint, x->Position, x->Rotation);

							std::cout << CollisionPoint.x << ',' << CollisionPoint.y << ',' << CollisionPoint.z << '\n';


							glm::vec3 r1 = CollisionPoint - i->Position;
							glm::vec3 r2 = CollisionPoint - x->Position;

							// R = theta(normalized unit vector) * R = angular * R;
							glm::vec3 Torque1 = glm::cross(r1, Impulse);
							glm::vec3 Torque2 = glm::cross(r2, Impulse);


							//i->AngularVelocity -= glm::inverse(InertiaTensor1) * Torque1;
							//x->AngularVelocity += glm::inverse(InertiaTensor2) * Torque2;


							glm::vec3 Correction = Normal * (Penetration) / TotalInverseMass;

							i->Position -= Correction / i->Mass;
							x->Position += Correction / x->Mass;
						};*/

						/*
							Example:

							float IMass = i->Static == true ? 100.0f : 1.0f;
							float XMass = x->Static == true ? 100.0f : 1.0f;

							float TotalMass = IMass + XMass;
							float RatioA = XMass / TotalMass;
							float RatioB = IMass / TotalMass;

							glm::vec3 CorrectionA = MinimumTranslationVector * (1.0f * RatioA);
							glm::vec3 CorrectionB = MinimumTranslationVector * (1.0f * RatioB);

							i->Position += CorrectionA;
							x->Position -= CorrectionB;

							glm::vec3 RelativeVelocity = x->Velocity - i->Velocity;
							float e = std::min(1.0f, 1.0f);  // Coefficient of restitution

							// Calculate normal impulse scalar


							float j = -(1 + e) * glm::dot(RelativeVelocity, MinimumTranslationVector);
							j /= glm::dot(MinimumTranslationVector, MinimumTranslationVector) * (1 / IMass + 1 / XMass);

							glm::vec3 Impulse = MinimumTranslationVector * j;
							i->Velocity -= Impulse / IMass;
							x->Velocity += Impulse / XMass;



							glm::vec3 TangentVelocity = x->Velocity - i->Velocity;
							TangentVelocity -= glm::dot(TangentVelocity, MinimumTranslationVector) * MinimumTranslationVector; // Remove normal component
							glm::vec3 FrictionImpulse = -TangentVelocity * .05f;

							i->Velocity -= FrictionImpulse / IMass;
							x->Velocity += FrictionImpulse / XMass;
							*/
						/*float len = glm::length(MinimumTranslationVector);

						if (len != 0)
						{
							glm::vec3 SeparationVector = MinimumTranslationVector * 1.0f;
							i->Position -= 0.5f * SeparationVector;
							x->Position += 0.5f * SeparationVector;

							// Calculate relative velocity
							glm::vec3 RelativeVelocity = x->Velocity - i->Velocity;

							// Calculate impulse magnitude (assuming perfect elasticity)
							float ImpulseMagnitude = dot(-RelativeVelocity, MinimumTranslationVector) * (1 + 1); // coefficient of restitution = 1 for perfect elasticity

							// Apply impulses
							i->Velocity -= (ImpulseMagnitude / i->Mass) * MinimumTranslationVector;
							x->Velocity += (ImpulseMagnitude / x->Mass) * MinimumTranslationVector;
							
						}*/
					}
						
			}
				
		};
	}

}

std::tuple<GLfloat*, GLfloat, GLuint, GLuint> Object::ReturnObjectData()
{
	return std::make_tuple(Vertices, VerticesSize, *Indices, IndicesSize);
}


/*
* Experimental function

std::vector<GLfloat> Object::ReturnTransformedVertices()
{
	std::vector<GLfloat> transformedVertices;
	size_t size = VerticesSize / sizeof(GLfloat) / 11;
	transformedVertices.reserve(size); // Reserve memory for transformed vertices

	glm::mat4 transform = glm::mat4(1.0f);
	transform = glm::translate(transform, Position); // Translate by object's position
	transform = glm::rotate(transform, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f)); // Rotate around x-axis
	transform = glm::rotate(transform, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f)); // Rotate around y-axis
	transform = glm::rotate(transform, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f)); // Rotate around z-axis

	// Apply transformation to each vertex
	for (size_t i = 0; i < size; i += 3)
	{
		glm::vec4 vertex = glm::vec4(Vertices[i], Vertices[i + 1], Vertices[i + 2], 1.0f); // Convert vertex to homogeneous coordinates
		vertex = transform * vertex; // Apply transformation
		transformedVertices.push_back(vertex.x);
		transformedVertices.push_back(vertex.y);
		transformedVertices.push_back(vertex.z);
	}

	return transformedVertices;
}

*/

glm::vec3 Object::CalculateCenterOfMass()
{
	std::vector<GLfloat> vertices = this->ReturnTransformedVertices();
	float Size = vertices.size() / 3;

	glm::vec3 CenterOfMass(0.0f,0.0f,0.0f);
	for (int i = 0; i < Size; i++)
	{
		glm::vec3 One(vertices[i * 3], vertices[i * 3 + 1], vertices[i * 3 + 2]);
		CenterOfMass += One;
	}
	CenterOfMass /= this->Mass;

	return CenterOfMass;
}

glm::mat3 Object::GetInertiaTensor()
{
	glm::vec3 CenterOfMass = this->CalculateCenterOfMass();
	std::vector<GLfloat> vertices = this->ReturnTransformedVertices();
	glm::mat3 InertiaTensor = {
		0.0f,0.0f,0.0f,
		0.0f,0.0f,0.0f,
		0.0f,0.0f,0.0f
	};


	float Size = vertices.size() / 3;
	for (int i = 0; i < Size; i++)
	{
		glm::vec3 One(vertices[i * 3], vertices[i * 3 + 1], vertices[i * 3 + 2]);

		float dx = One.x - CenterOfMass.x;
		float dy = One.y - CenterOfMass.y;
		float dz = One.z - CenterOfMass.z;

		InertiaTensor[0][0] += (dy * dy + dz * dz);
		InertiaTensor[0][1] += (-dx * dy);
		InertiaTensor[0][2] += (-dx * dz);

		InertiaTensor[1][0] += (-dy * dx);
		InertiaTensor[1][1] += (dx * dx + dz * dz);
		InertiaTensor[1][2] += (-dy * dz);

		InertiaTensor[2][0] += (-dz * dx);
		InertiaTensor[2][1] += (-dz * dy);
		InertiaTensor[2][2] += (dx * dx + dy * dy);
	}

	return InertiaTensor;
	/*glm::vec3 Size = this->Size;
	float Mass = this->Mass;
	float xi = Size.y * Size.y;
	xi = (Mass * (xi + xi + xi)) / 12.0f;
	glm::mat3 InertiaTensor = {
		{xi, 0.0f, 0.0f},
		{0.0f, xi, 0.0f},
		{0.0f, 0.0f, xi}
	};

	return InertiaTensor;*/
}

std::vector<GLfloat> Object::ReturnTransformedVertices()
{
	std::vector<GLfloat> Transformed;
	size_t Size = (VerticesSize / sizeof(GLfloat) / 11) * 3; 
	Transformed.resize(Size); // Reserve memory for transformed vertices

	glm::mat4 transform = glm::mat4(1.0f);
	transform = glm::translate(transform, Position); // Translate by object's position
	transform = glm::rotate(transform, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f)); // Rotate around x-axis
	transform = glm::rotate(transform, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f)); // Rotate around y-axis
	transform = glm::rotate(transform, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f)); // Rotate around z-axis

	transform = glm::scale(transform, this->Size);

	//std::cout << Size << std::endl;

	// Apply transformation to each vertex
	for (size_t i = 0; i < (VerticesSize / (sizeof(GLfloat) * 11)); i++)
	{
		/*
			int Index = PackedIndices[i] * Offset;
			float X = PackedVertices[Index];
			float Y = PackedVertices[Index + 1];
			float Z = PackedVertices[Index + 2];
		*/

		int Index = i*11;

		//std::cout << i << std::endl;
		glm::vec4 vertex = glm::vec4(Vertices[Index], Vertices[Index+1], Vertices[Index+2], 1.0f); // Convert vertex to homogeneous coordinates
		vertex = transform * vertex; // Apply transformation
		Transformed[i*3] = (vertex.x);
		Transformed[i*3+1] = (vertex.y);
		Transformed[i*3+2] = (vertex.z);
	
		//std::cout << vertex.x << ',' << vertex.y << ',' << vertex.z << '\n';
	}

	return Transformed;
}

Light::Light(Camera& cam, glm::vec3 pos, glm::vec4 color)
{
	Lights.push_back(this);
	Color = color;
	//Adornee = &obj;
	Position = pos;
	// only thing now is to find the file location...
	ShaderProgram = std::make_unique<Shader>("Shaders\\Light.vert", "Shaders\\Light.frag");
	Cam = &cam;

	/*vao = std::make_unique<VAO>();
	vao->Bind();

	auto Values = Adornee->ReturnObjectData();
	GLfloat Vertices = std::get<0>(Values);
	GLfloat VSize = std::get<1>(Values);
	GLuint Indices = std::get<2>(Values);
	GLuint ISize = std::get<3>(Values);
	vbo = std::make_unique<VBO>(&Vertices, VSize);
	ebo = std::make_unique<EBO>(&Indices, ISize);

	vao->LinkAttrib(*vbo, 0, 3, GL_FLOAT, 9 * sizeof(float), (void*)0);
	//vao->LinkAttrib(*vbo, 1, 3, GL_FLOAT, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	//vao->LinkAttrib(*vbo, 2, 3, GL_FLOAT, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	//VAO1.LinkAttrib(VBO1, 3, 3, GL_FLOAT, 11 * sizeof(float), (void*)(8 * sizeof(float)));
	vao->Unbind();
	vbo->Unbind();
	ebo->Unbind();*/
}

void Light::Draw()
{
	ShaderProgram->Activate();
	//glUniformMatrix4fv(glGetUniformLocation(ShaderProgram->ID, "model"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0f)));
	glUniform4f(glGetUniformLocation(ShaderProgram->ID, "LightColor"), Color.x, Color.y, Color.z, Color.w);
	glUniform3f(glGetUniformLocation(ShaderProgram->ID, "LightPos"), Position.x, Position.y, Position.z);
	glUniform3f(glGetUniformLocation(ShaderProgram->ID, "CamPos"), Cam->Position.x, Cam->Position.y, Cam->Position.z);
	
	/*Adornee->ShaderProgram->Activate();
	glUniformMatrix4fv(glGetUniformLocation(Adornee->ShaderProgram->ID, "model"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0f)));
	glUniform4f(glGetUniformLocation(Adornee->ShaderProgram->ID, "LightColor"), Color.x, Color.y, Color.z, Color.w);
	glUniform3f(glGetUniformLocation(Adornee->ShaderProgram->ID, "LightPos"), Position.x, Position.y, Position.z);
	*/


	Cam->Matrix(*ShaderProgram, "CamMatrix");
	/*/vao->Bind();*/
}


void Light::Destroy()
{
	auto Light = std::find(Lights.begin(), Lights.end(), this);
	Lights.erase(Light);
	ShaderProgram->Release();
	/*vao->Release();
	vbo->Release();
	ebo->Release();*/
}
