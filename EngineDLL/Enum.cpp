#include "Enum.h"

Vertice::Vertice(glm::vec3 p, int i)
{
	Point = p;
	ID = i;
}
Vertice::~Vertice()
{
	////std::cout << "Out of scope:" << ID << std::endl;
}
;

HalfEdge::HalfEdge(Vertice& v, const glm::vec3 normal, Face* face, int index)
{
	//////std::cout << "INDEX:" << Index << std::endl;
	
	Vertex = &v;
	Normal = normal;
	CurrentFace = face;
	Index = index;

	//////std::cout << index << std::endl;
	UV = glm::vec2(v.Point.x, v.Point.y);
}



Face::Face(HalfEdge* halfedge)
{

	Edge = halfedge;
};

float HalfEdge::GetLength() {
	return glm::distance(this->Vertex->Point, this->Twin->Vertex->Point);
};


bool IsMultiple(int number, int multiple) {
	return number % multiple == 0;
}

float HarmonicWeight(HalfEdge* edge) {
	// length of edge shared by the two triangles.
	float c = edge->GetLength();

	float a1 = glm::distance(edge->Next->Vertex->Point, edge->Next->Next->Vertex->Point);
	float b1 = glm::distance(edge->Next->Next->Vertex->Point, edge->Next->Next->Next->Vertex->Point);

	edge = edge->Twin;
	//////std::cout << edge->Next->Index << ":" << edge->Next->Next->Index << std::endl;
	float a2 = glm::distance(edge->Next->Vertex->Point, edge->Next->Next->Vertex->Point);
	float b2 = glm::distance(edge->Next->Next->Vertex->Point, edge->Next->Next->Next->Vertex->Point);

	// use the cosine law to compute cos(u) and cos(v)
	float cos_u = (b1 * b1 + a1 * a1 - c * c) / (2.0f * b1 * a1);
	float cos_v = (b2 * b2 + a2 * a2 - c * c) / (2.0f * b2 * a2);

	float sin_u = sqrt(1.0 - cos_u * cos_u);
	float sin_v = sqrt(1.0 - cos_v * cos_v);

	float weight;
	weight = (cos_u / sin_u + cos_v / sin_v) * 0.5f;

	return weight;
};

/*
void AssignNextPrevEdges(std::vector<HalfEdge*>& Edges, int Indices)
{
	// To set the next & prev vectors for the half-edges
	for (int i = 0; i < Indices; i++) {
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

	}
}
*/

void AssignNextPrevEdges(std::vector<HalfEdge*>& Edges, int Indices)
{
	// To set the next & prev vectors for the half-edges
	int Count = 0;
	int Max = 3;
	for (int i = 0; i < Indices; i++) {
		// Not sure this is the best case method for applying for odd cases but it works so, thats great!
		if (IsMultiple(Edges.size(), 2) && !IsMultiple(Edges.size(), 3) && Edges[i]->Boundary)
		{
			Edges[i]->Next = Edges[Count == 0 ? i + Max : i - 1];
			Edges[i]->Prev = Edges[Count == Max ? i - Max : i + 1];

			////std::cout << Edges[i]->Index << ":" << Count << std::endl;
			
			Count >= Max ? Count = 0 : Count++;
			Count == 0 ? Max = 2 : Max = Max;
		}
		else
		{ 

			Edges[i]->Next = Edges[IsMultiple(i + 1, 3) && i != 0 ? i - 2 : i + 1];
			Edges[i]->Prev = Edges[IsMultiple(i + 1, 3) || i == 0 ? i + 2 : i - 1];
			/*if (IsMultiple(i + 1, 3) && i != 0)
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
			}*/
		}
	}
}


void AssignHalfEdges(std::vector<HalfEdge*>& HalfEdges) {
	std::map<std::pair<Vertice*, Vertice*>, HalfEdge*> TwinMap;
	
	// Make pairs
	for (HalfEdge* Edge : HalfEdges)
	{
		// Normal calculation
		if (IsMultiple(Edge->Index + 1, 3) || Edge->Index == 0)
		{
			HalfEdge* Edge1 = Edge->Next;
			HalfEdge* Edge2 = Edge1->Next;

			glm::vec3 v0 = Edge->Vertex->Point;
			glm::vec3 v1 = Edge1->Vertex->Point;
			glm::vec3 v2 = Edge2->Vertex->Point;

			glm::vec3 FullEdge1 = v1 - v0;
			glm::vec3 FullEdge2 = v2 - v0;
			glm::vec3 Normal = glm::normalize(glm::cross(FullEdge1, FullEdge2));

			Edge->Normal = Normal;
			Edge1->Normal = Normal;
			Edge2->Normal = Normal;
		}

		Vertice* StartVertex = Edge->Vertex;
		Vertice* EndVertex = Edge->Next->Vertex;
		TwinMap[std::make_pair(StartVertex, EndVertex)] = Edge;
	};

	// Assign Twin Half Edges
	//std::cout << HalfEdges.size() << std::endl;

	// Error CONSISTENTLY happens here? Might it be something to do with writing new boundary edges?
	std::vector<HalfEdge*> ScopeEdges = HalfEdges; // Shallow copy fixes the half edge issue of getting invalid constructed values for some reason? (I THINK?? FROM TESTING SO FAR??)
	for (HalfEdge* CurrentEdge : ScopeEdges)
	{
		// Twin handling


		Vertice* StartVertex = CurrentEdge->Vertex;
		Vertice* EndVertex = CurrentEdge->Next->Vertex;
		HalfEdge* Twin = TwinMap[std::make_pair(EndVertex, StartVertex)];
		if (Twin && Twin != nullptr)
		{
			CurrentEdge->Twin = Twin;
		}
		else
		{
			// IS boundary edge!
			////std::cout << "Boundary Edge:" << Edge->Index << std::endl;
			int Index = HalfEdges.size();
			HalfEdge* BoundaryEdge = new HalfEdge(*EndVertex, glm::vec3(0.0f), nullptr, (Index));
			HalfEdges.resize(Index + 1, BoundaryEdge);
			
			BoundaryEdge->Twin = CurrentEdge;
			BoundaryEdge->Boundary = true;
			CurrentEdge->Twin = BoundaryEdge;
			//BoundaryEdge->Next = Edge->Prev;
			
		}
	};
	
	/*// Loop through the half-edges to find the twin
	for (HalfEdge* CandidateEdge : HalfEdges) {
		if (CandidateEdge->Vertex->Point == Edge->Next->Vertex->Point && CandidateEdge->Next->Vertex->Point == Edge->Vertex->Point) {
			
			return CandidateEdge;
		}
	}
	////std::cout << "NULLPTR!" << std::endl;
	// If the twin is not found, return nullptr (optional handling depending on the case)
	return nullptr;*/
}

bool IsBoundary(HalfEdge* HalfEdge) { // Might need to revise this a bit.
	return HalfEdge->CurrentFace == nullptr;
}


HalfEdge* GetNextBoundary(HalfEdge* NextEdge) {
	//////std::cout << BoundaryEdge->Index << std::endl;
	//HalfEdge* NextEdge = BoundaryEdge->Next;
	HalfEdge* NextBoundaryEdge = nullptr;
	HalfEdge* CurrentEdge = NextEdge;
	do {
		if (CurrentEdge->Boundary) {
			NextBoundaryEdge = CurrentEdge;
			break;
		}
		CurrentEdge = CurrentEdge->Twin->Next;
	} while (CurrentEdge != NextEdge);

	return NextBoundaryEdge;
}

/*HalfEdge* FindNextBoundaryHalfEdge(HalfEdge* CurrentEdge) {
	HalfEdge* NextEdge = CurrentEdge->Next;
	while (NextEdge != CurrentEdge && NextEdge->Twin != nullptr) {
		NextEdge = NextEdge->Twin->Next;
	}
	return NextEdge;
}*/

// Not sure what the right amount of iterations this is, but I'm only assuming it's this much??
	// I'm genuinely trying to comprehend this, and based on the example we're looking at, it seems
	// like it doesn't get passed a lot, that or it's SPECIFIC HEID's which make it actually ABLE to
	// fit such a tight squeeze in the first place, either or it's really confusing, I guess we've
	// gotten this far though, all we can do is keep pushing, good job Joshua, even if you're going
	// slow, you're doing amazing!


std::vector<GLfloat> ComputeUVCoordinates(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices)
{
	HalfEdge* FirstBoundary = edges.back();
	HalfEdge* CurrentBoundary = edges.back();
	// First boundary
	for (int x = 0; x < edges.size(); x++)
	{
		HalfEdge* he = edges[x];
		if (he->Boundary)
		{
			FirstBoundary = he;
			break;
		}
	}

	// Get the other boundaries
	std::vector<HalfEdge*> BoundaryEdges;
	std::vector<Vertice*> BoundaryVertices;
	std::vector<float> EdgeLengths;
	std::set<int> BoundarySet;
	float TotalEdgeLength = 0;

	HalfEdge* PreviousBoundary = FirstBoundary;
	CurrentBoundary = FirstBoundary;


	HalfEdge* ThreeInterval = FirstBoundary->Next->Next;

	// Problem:
	// 1 -> 2 -> 3 -> CYCLE, that's the issue with the boundary edges iterating in the while loop
	// So we need to actually find a way to cycle through ALL the boundary edges instead of just the triangle, because it only gets 3
	// from this issue, so we effectively need to find a way to iterate through them avoiding the cyclic loop
	
	// Solution:
	// Create an external half edge pointer that updates every 3 intervals, and if its a cycle (points to the last first one, move to the next)

	do {
		BoundaryEdges.push_back(CurrentBoundary);
		BoundaryVertices.push_back(CurrentBoundary->Vertex);
		BoundarySet.insert(CurrentBoundary->Vertex->ID);

		EdgeLengths.push_back(TotalEdgeLength);
		CurrentBoundary = CurrentBoundary->Index + 1 >= edges.size() ? FirstBoundary : GetNextBoundary(edges[(CurrentBoundary->Index + 1)]);
		//////std::cout << edges[(CurrentBoundary->Index)]->Index << std::endl;
		/*if (ThreeInterval == CurrentBoundary)
		{
			CurrentBoundary = edges[CurrentBoundary->Index + 1];
			ThreeInterval = CurrentBoundary;
		}
		else if (CurrentBoundary->Index == edges.size())
			CurrentBoundary = FirstBoundary;
		else
			CurrentBoundary = CurrentBoundary->Next;
		*/

		TotalEdgeLength += glm::distance(PreviousBoundary->Vertex->Point, CurrentBoundary->Vertex->Point);
		PreviousBoundary = CurrentBoundary;
	} while (CurrentBoundary != FirstBoundary);


	Eigen::VectorXd BX(NumberOfVertices);
	Eigen::VectorXd BY(NumberOfVertices);

	for (int i = 0; i < NumberOfVertices; i++) {
		BX[i] = 0.0f;
		BY[i] = 0.0f;
	}

	for (int i = 0; i < BoundaryVertices.size(); i++)
	{
		Vertice* VID = BoundaryVertices[i];
		//glm::vec3 SV = HEID->StartVertex;
		double Theta = (EdgeLengths[i] / TotalEdgeLength) * 2.0f * PI;
		BX[VID->ID] = cos(Theta);
		BY[VID->ID] = sin(Theta);
	}

	SparseMatrix A(NumberOfVertices, NumberOfVertices);

	typedef Eigen::Triplet<double> T;
	std::vector<T> TripletList1;
	std::vector<double> Diagonal;
	Diagonal.resize(NumberOfVertices, 0);

	for (int i = 0; i < edges.size(); i++)
	{
		HalfEdge* HalfEdge = edges[i];
		
		// Don't account for boundaries
		if (HalfEdge->Boundary)
		{
			continue;
		}

		Vertice* v0 = HalfEdge->Vertex;
		Vertice* v1 = HalfEdge->Twin->Vertex;

		int ID0 = v0->ID;
		int ID1 = v1->ID;

		
		float Weight = HarmonicWeight(HalfEdge);
		//////std::cout << Weight << std::endl;


		if (BoundarySet.count(ID0) == 0) {
			TripletList1.push_back(T(ID0, ID1, Weight));
		}
		if (BoundarySet.count(ID1) == 0) {
			TripletList1.push_back(T(ID1, ID0, Weight));
		}

		Diagonal[ID0] -= Weight;
		Diagonal[ID1] -= Weight;
	}


	for (int i = 0; i < Diagonal.size(); i++)
	{
		if (BoundarySet.count(i) > 0)
		{
			TripletList1.push_back(T(i, i, 0.5));
		}
		else
		{
			TripletList1.push_back(T(i, i, Diagonal[i]));
		}
	}

	A.setFromTriplets(TripletList1.begin(), TripletList1.end());



	Eigen::SparseLU<SparseMatrix> Solver;
	Solver.compute(A);

	/*for (int x = 0; x < A.outerSize(); x++)
	{
		for (Eigen::SparseMatrix<double>::InnerIterator it(A, x); it; ++it) {
			////std::cout << "Value at (" << it.row() << ", " << it.col() << ") = " << it.value() << std::endl;
		}
	}
	////std::cout << std::endl;*/
	
	VectorXd x(NumberOfVertices);
	VectorXd y(NumberOfVertices);

	x = Solver.solve(BX);
	y = Solver.solve(BY);


	std::vector<std::vector<GLfloat>> Data;
	std::vector<GLfloat> UV;
	Data.resize(NumberOfVertices);
	int Index = 0;
	for (HalfEdge* HE : edges)
	{
		Vertice* V = HE->Vertex;
		glm::vec2 UVC(x[V->ID], y[V->ID]);
		
		Data[V->ID] = { UVC.x, UVC.y };
	}

	for (const auto& IV : Data) {
		UV.insert(UV.end(), IV.begin(), IV.end());
	}

	return UV;
}


/*
Ideas:

1.) Follow through with the Ax = r linear system, and define the fixed points as either the boundary edges or not the boundary edges
|
 ---> Wouldn't work because boundary edges don't actually exist on some meshes

2.) Figure out a way to convert the SparseMatrix A to a vector in the way you originally are, just by tweaking it possibly?

*/

/*
wip iteration
typedef Eigen::Triplet<double> T;

	int NumberOfFaces = faces.size();
	int NumberOfEdges = edges.size();

	std::vector<T> TripletList1;

	int FaceID = 0;
	for (const Face* face : faces)
	{
		HalfEdge* HE = face->Edge;

		for (int i = 0; i < 3; i++)
		{
			glm::vec3 v = HE->Next->Vertex->Point;
			glm::vec2 UV = HE->UV;
			int HEID = HE->Next->Vertex->ID;

			TripletList1.push_back(T(FaceID, HEID, UV[0]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID + NumberOfVertices, UV[0]));
			TripletList1.push_back(T(FaceID, HEID + NumberOfVertices, -UV[1]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID, UV[1]));

			HE = HE->Next;
			//b[FaceID] = UV.x;
			//b[NumberOfFaces + FaceID] = UV.y;
		}

		FaceID++;
	}

	std::vector<GLfloat> UV;

	return UV;

*/

/*
Tangent calculating function
for (int i = 0; i < Indices.size(); i += 3)
	{
		int Index0 = Indices[i]*3;
		GLfloat X0 = Vertices[Index0];
		GLfloat Y0 = Vertices[Index0+1];
		GLfloat Z0 = Vertices[Index0+2];

		int Index1 = Indices[i+1] * 3;
		GLfloat X1 = Vertices[Index1];
		GLfloat Y1 = Vertices[Index1 + 1];
		GLfloat Z1 = Vertices[Index1 + 2];

		int Index2 = Indices[i + 2] * 3;
		GLfloat X2 = Vertices[Index2];
		GLfloat Y2 = Vertices[Index2 + 1];
		GLfloat Z2 = Vertices[Index2 + 2];

		glm::vec3 V0(X0, Y0, Z0);
		glm::vec3 V1(X1, Y1, Z1);
		glm::vec3 V2(X2, Y2, Z2);

		glm::vec3 Edge0 = V1 - V0;
		glm::vec3 Edge1 = V2 - V0;

		float DeltaU1 = X1 - X0;
		float DeltaV1 = Y1 - Y0;

		float DeltaU2 = X2 - X0;
		float DeltaV2 = Y2 - Y0;

		float f = 1.0 / (DeltaU1*DeltaV2 - DeltaU2*DeltaV1);
		glm::vec3 tangent;
		tangent.x = f * (DeltaV2*Edge0.x - DeltaV1*Edge1.x);
		tangent.y = f * (DeltaV2 * Edge0.y - DeltaV1 * Edge1.y);
		tangent.z = f * (DeltaV2 * Edge0.z - DeltaV1 * Edge1.z);

		TexCoords.push_back(tangent.x);
		TexCoords.push_back(tangent.y);
	}
*/

std::vector<GLfloat> CalculateTextureCoordinates(int NumberOfVertices, std::vector<GLfloat>& Vertices, std::vector<GLuint>& Indices)
{
	/*
	What works with the cube!
	std::vector<GLfloat> TexCoords = {
		 0.0, 1.0,
		 1.0, 1.0,
		 1.0, 0.0,
		 0.0, 0.0,

		 0.0, 0.0,
		 0.0, 1.0,
		 1.0, 1.0,
		 1.0, 0.0,

		 0.0, 1.0,
		 1.0, 1.0,
		 1.0, 0.0,
		 0.0, 0.0,

		 1.0, 1.0,
		 1.0, 0.0,
		 0.0, 0.0,
		 0.0, 1.0,

		 0.0, 1.0,
		 1.0, 1.0,
		 1.0, 0.0,
		 0.0, 0.0,

		 0.0, 0.0,
		 1.0, 0.0,
		 1.0, 1.0,
		 0.0, 1.0,
	};*/

	//std::cout << "||||||||||||\n";
	std::vector<GLfloat> TexCoords;
	//TexCoords.resize(NumberOfVertices * 2);
	 
	float MaxX = Vertices[0];
	float MaxY = Vertices[1];
	for (int i = 0; i < NumberOfVertices; i++) {
		int Index = i * 3;
		GLfloat x = Vertices[i];
		GLfloat y = Vertices[i+1];
		if (x > MaxX) MaxX = x;
		if (y > MaxY) MaxY = y;
	}

	// Generate UV coordinates
	
	for (int i = 0; i < NumberOfVertices; i++) {
		int Index = i * 3;
		GLfloat x = Vertices[i];
		GLfloat y = Vertices[i + 1];
		float u = x / MaxX;
		float v = y / MaxY;
		TexCoords.push_back(u);
		TexCoords.push_back(v);
	}


	/*for (int i = 0; i < NumberOfVertices; ++i) {
		float x = Vertices[i * 3];
		float y = Vertices[i * 3 + 1];
		float z = Vertices[i * 3 + 2];

		TexCoords[i * 2] = (x + 0.5f);  // Map x to U
		TexCoords[i * 2 + 1] = (y + 0.5f);  // Map y to V
	}*/

	/*
	for (int i = 0; i < NumberOfVertices; i++) {
		GLfloat x = Vertices[i];
		GLfloat y = Vertices[i + 1];
		GLfloat z = Vertices[i + 2];
		float u = (x + 0.5f) / 1.0f;  // Map x to [0, 1]
		float v = (y + 0.5f) / 1.0f;  // Map y to [0, 1]
		TexCoords[i] = u;
		TexCoords[i + 1] = v;
	}
	*/

	/*TexCoords.resize(NumberOfVertices * 2);
	int VertexCount = NumberOfVertices / 2;

	float max_X = -INFINITY;
	float min_X = INFINITY;
	float max_Y = -INFINITY;
	float min_Y = INFINITY;

	for (int i = 0; i < NumberOfVertices; i++) {
		int Index = i * 3;
		GLfloat x = Vertices[Index > 0 ? Index - 2 : Index];
		GLfloat y = Vertices[Index > 0 ? Index - 2 : Index + 1];
		//GLfloat z = Vertices[i + 2];
		
		min_X = glm::min(min_X, x);
		min_Y = glm::min(min_Y, y);
		max_X = glm::max(max_X, x);
		max_Y = glm::max(max_Y, y);
	}
	
	float k_x = 2 / (max_X - min_X);
	float k_y = 2 / (max_Y - min_Y);

	for (int i = 0; i < NumberOfVertices; i++) {
		int Index = i * 3;
		GLfloat x = Vertices[Index > 0 ? Index - 2 : Index];
		GLfloat y = Vertices[Index > 0 ? Index - 2 : Index + 1];
		TexCoords[i * 2] = (x - min_X) * k_x;
		TexCoords[i * 2] = (y - min_Y) * k_y;
	}*/
	return TexCoords;
}

std::vector <GLfloat> CalculateUVCoordinatesLSCM(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices)
{
	Eigen::SparseMatrix<double> A(NumberOfVertices, NumberOfVertices);
	Eigen::VectorXd b(NumberOfVertices);

	Eigen::SparseLU<Eigen::SparseMatrix<double>> solver;
	solver.compute(A);
	Eigen::VectorXd uv(NumberOfVertices * 2); // 2D UV coordinates
	std::vector <GLfloat> UVReturn;
	int NumVertices = NumberOfVertices*2;
	UVReturn.resize(NumVertices);
	if (solver.info() == Eigen::Success) {
		uv = solver.solve(b);

		// Update the 3D vertex positions with the 2D UV coordinates
		for (size_t i = 0; i < NumVertices; i++) {
			UVReturn[i] = uv(i);
		}
	}

	return UVReturn;
} 

/*
std::vector<GLfloat> CalculateUVCoordinatesLSCM(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices)
{
	int NumberOfFaces = faces.size();
	int NumberOfEdges = edges.size();


	typedef Eigen::Triplet<double> T;
	std::vector<T> TripletList1;
	//TripletList1.resize(0);
	VectorXd b(2 * NumberOfFaces); // Update to 2 * NumberOfFaces

	int FaceID = 0;
	for (const Face* face : faces)
	{
		HalfEdge* HE = face->Edge;

		for (int i = 0; i < 3; i++)
		{
			glm::vec3 v = HE->Next->Vertex->Point;
			glm::vec2 UV = HE->UV;
			int HEID = HE->Next->Vertex->ID;

			TripletList1.push_back(T(FaceID, HEID, UV[0]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID + NumberOfVertices, UV[0]));
			TripletList1.push_back(T(FaceID, HEID + NumberOfVertices, -UV[1]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID, UV[1]));

			HE = HE->Next;
			b[FaceID] = UV.x;
			b[NumberOfFaces + FaceID] = UV.y;
		}

		FaceID++;
	}

	std::cout << NumberOfFaces * NumberOfFaces << " && " << TripletList1.size() << std::endl;

	SparseMatrix A(2 * NumberOfFaces, 2 * NumberOfVertices);
	A.setFromTriplets(TripletList1.begin(), TripletList1.end());

	Eigen::LeastSquaresConjugateGradient<Eigen::SparseMatrix<double>> LSCG;
	LSCG.compute(A);
	VectorXd x = LSCG.solve(b);

	std::vector<std::vector<GLfloat>> Data;
	std::vector<GLfloat> UV;
	Data.resize(NumberOfVertices);
	int Index = 0;
	for (int i = 0; i < NumberOfVertices; i++)
	{
		Vertice* V = edges[i]->Vertex;
		glm::vec2 UVC(x[i], x[i + NumberOfVertices]);

		Data[i] = { UVC.x, UVC.y };
	}

	// Maybe figure out if this is sorting wrong, compare the UV data to older equation data of more "tolerable" results, and then try to make the formula aim to create those desired outputs?
	for (const auto& IV : Data) {
		UV.insert(UV.end(), IV.begin(), IV.end());
	}

	return UV;
}
*/

/*
void ComputeUVCoordinates(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices)
{
	int NumberOfFaces = faces.size();
	int NumberOfEdges = edges.size();

	////std::cout << NumberOfVertices << " && " << NumberOfFaces << std::endl;

	typedef Eigen::Triplet<double> T;
	std::vector<T> TripletList1;
	TripletList1.resize(NumberOfFaces);
	VectorXd b(2 * NumberOfFaces); // Update to 2 * NumberOfFaces

	int FaceID = 0;
	for (const Face* face : faces)
	{
		HalfEdge* HE = face->Edge;

		for (int i = 0; i < 3; i++)
		{
			glm::vec3 v = HE->Next->StartVertex;
			glm::vec2 UV = HE->UV;
			int HEID = HE->Next->Index;

			TripletList1.push_back(T(FaceID, HEID, UV[0]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, NumberOfVertices + HEID, UV[0]));
			TripletList1.push_back(T(FaceID, NumberOfVertices + HEID, -UV[1]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID, UV[1]));

			HE = HE->Next;
			b[FaceID] = UV.x;
			b[NumberOfFaces + FaceID] = UV.y;
		}

		// Set UV coordinates for the face (only once per face)

		FaceID++;
	}

	SparseMatrix A(2 * NumberOfFaces, 2 * NumberOfVertices);
	A.setFromTriplets(TripletList1.begin(), TripletList1.end());

	Eigen::LeastSquaresConjugateGradient<Eigen::SparseMatrix<double>> LSCG;
	LSCG.compute(A);
	VectorXd x = LSCG.solve(b);

	for (int i = 0; i < NumberOfVertices; i++)
	{
		HalfEdge* Edge = edges[i];

		glm::vec2 UVCoordinates(x[i], x[i + NumberOfVertices]);
		Edge->UV = UVCoordinates;
	}
}
*/

/*

void ComputeUVCoordinates(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices)
{
	int NumberOfFaces = faces.size();
	int NumberOfEdges = edges.size();
	int NumberOfFixedVertices = NumberOfVertices / 2;
	////std::cout << NumberOfVertices << " && " << NumberOfFaces << std::endl;

	typedef Eigen::Triplet<double> T;
	std::vector<T> TripletList1;
	std::vector<T> TripletList2;

	TripletList1.reserve(NumberOfFaces);
	TripletList2.reserve(NumberOfFaces);

	VectorXd b(2 * NumberOfFixedVertices);

	int FaceID = 0;

	for (int k = 0; k < NumberOfFixedVertices; k++)
	{
		Face* face = faces[k];
		HalfEdge* HE = face->Edge;

		glm::vec2 UV = HE->UV;
		int HEID = HE->Next->Index;

	}

	FaceID = 0;
	for (const Face* face : faces)
	{

		HalfEdge* HE = face->Edge;
		//////std::cout << HE->Index << std::endl;
		for (int i = 0; i < 3; i++)
		{
			glm::vec3 v = HE->Next->StartVertex;
			glm::vec2 UV = HE->UV;
			int HEID = HE->Next->Index;
			////std::cout << HEID << std::endl;
			TripletList1.push_back(T(FaceID, HEID, UV[0]));
			TripletList1.push_back(T(NumberOfFaces + FaceID,NumberOfVertices + HEID, UV[0]));
			TripletList1.push_back(T(FaceID, NumberOfVertices + HEID, -UV[1]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID, UV[1]));

			if (IsMultiple(FaceID, NumberOfFixedVertices))
			{
				////std::cout << "Fired" << std::endl;
				glm::vec3 s = HE->StartVertex;
				TripletList2.push_back(T(FaceID, HEID, s[0]));
				TripletList2.push_back(T(NumberOfFaces + FaceID, NumberOfFixedVertices + HEID, s[0]));
				TripletList2.push_back(T(FaceID, NumberOfFixedVertices + HEID, -s[1]));
				TripletList2.push_back(T(NumberOfFaces + FaceID, HEID, s[1]));


				b[HEID] = UV.x;
				b[NumberOfFixedVertices /  + HEID] = UV.y;
			}

			HE = HE->Next;
		}
		FaceID++;
	}


	SparseMatrix A(2 * NumberOfFaces, 2 * NumberOfVertices);
	SparseMatrix B(2 * NumberOfFaces, 2 * NumberOfFixedVertices);
	A.setFromTriplets(TripletList1.begin(), TripletList1.end());
	B.setFromTriplets(TripletList2.begin(), TripletList2.end());


	VectorXd r, x;

	r = B * b;
	r = r * -1;

	Eigen::LeastSquaresConjugateGradient<Eigen::SparseMatrix<double>> LSCG;
	LSCG.compute(A);
	x = LSCG.solve(b);


	for (int i = 0; i < NumberOfVertices; i++)
	{
		HalfEdge* Edge = edges[i];
		glm::vec2 UVCoordinates(x[i], x[i + NumberOfVertices]);
		Edge->UV = UVCoordinates;
	}
}

*/

/*
void ComputeUVCoordinates(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices)
{
	int NumberOfFaces = faces.size();
	int NumberOfEdges = edges.size();
	int NumberOfFixedVertices = NumberOfFaces / 2;
	////std::cout << NumberOfVertices << " && " << NumberOfFaces << std::endl;

	typedef Eigen::Triplet<double> T;
	std::vector<T> TripletList1;
	TripletList1.reserve(NumberOfFaces);
	//std::vector<T> TripletList2;
	//TripletList2.reserve(NumberOfVertices);
	VectorXd b(2 * NumberOfFaces);

	int FaceID = 0;

	for (const Face* face : faces)
	{
		
		HalfEdge* HE = face->Edge;
		////std::cout << HE->Index << std::endl;
		for (int i = 0; i < 3; i++)
		{
			glm::vec3 v = HE->Next->StartVertex;
			glm::vec2 UV = HE->UV;
			int HEID = HE->Next->Index;
			////std::cout << HEID << std::endl;
			TripletList1.push_back(T(FaceID, HEID, UV[0]));
			TripletList1.push_back(T(NumberOfFaces + FaceID,NumberOfVertices + HEID, UV[0]));
			TripletList1.push_back(T(FaceID, NumberOfVertices + HEID, -UV[1]));
			TripletList1.push_back(T(NumberOfFaces + FaceID, HEID, UV[1]));

			b[HEID] = HE->UV.x;
			b[NumberOfFixedVertices + HEID] = HE->UV.y;
			HE = HE->Next;
		}
		FaceID++;
	}


	SparseMatrix A(2 * NumberOfFaces, 2 * NumberOfVertices);
	A.setFromTriplets(TripletList1.begin(), TripletList1.end());

	Eigen::LeastSquaresConjugateGradient<Eigen::SparseMatrix<double>> LSCG;
	LSCG.compute(A);
	VectorXd x = LSCG.solve(b);


	for (int i = 0; i < NumberOfVertices; i++)
	{
		HalfEdge* Edge = edges[i];
		glm::vec2 UVCoordinates(x[i], x[i + NumberOfVertices]); 
		Edge->UV = UVCoordinates;
	}
}
*/

/*
* Past UV Coordinate calculation function
* 
* 
* 
* 
* 
for (HalfEdge*& Edge : edges)
	{
		HalfEdge* CurrentEdge = Edge;
		glm::vec2 F_Edge = Edge->UV; // Initialize UV coordinate (f(e)) for the current half-edge

		// Step 3: Iterate over neighboring half-edges (connected to the current half-edge's start vertex)
		do
		{
			HalfEdge* NextEdge = CurrentEdge->Next; // Get the next half-edge connected to the current vertex

			glm::vec2 f_NextEdge = NextEdge->UV;
			float Length = glm::length(CurrentEdge->StartVertex - NextEdge->StartVertex);

			F_Edge += CurrentEdge->Weight * Length * (F_Edge - f_NextEdge);

			CurrentEdge = CurrentEdge->Twin->Next; // Move to the next half-edge (in the twin face)
		} while (CurrentEdge != Edge); // Loop until we complete the circular loop of half-edges around the current half-edge

		Edge->UV = F_Edge;
	}
*/
