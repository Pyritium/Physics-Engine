#include "Collider.h"
#include "Instance.h"
#define ORIGIN glm::vec3(0.0f,0.0f,0.0f)

// COLLIDER



/*Collider::Collider(std::vector<GLfloat> vertices)
{
	Vertices = vertices;
}*/

template <typename Container>
int GetElement(const Container& arr, int size, int index) {
	bool oob = index < 0 || index >= size;
	return oob ? arr[index % size] : arr[index];
}

float CalculateVolume(const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices)
{
	float Total = 0.0f;
	int indicessize = indices.size() / sizeof(GLuint);
	for (size_t i = 2; i < indicessize; i += 3)
	{
		int sci = static_cast<int>(i);
		int Index = GetElement(indices, indicessize, (sci - 2)) * 3;
		int Index2 = GetElement(indices, indicessize, (sci - 1)) * 3;
		int Index3 = GetElement(indices, indicessize, (sci)) * 3;

		//std::cout << indices[0] << ',' << Index << std::endl;

		glm::vec3 current(vertices[Index], vertices[Index + 1], vertices[Index + 2]);
		glm::vec3 next(vertices[Index2], vertices[Index2 + 1], vertices[Index2 + 2]);
		glm::vec3 nextnext(vertices[Index3], vertices[Index3 + 1], vertices[Index3 + 2]);

		Total += abs(glm::dot(current, glm::cross(next, nextnext))) / 6.0f;
	};



	return Total;
}


bool IsOdd(int i)
{
	return (i % 3 == 0);
}


void CalculateAxes(std::vector<GLfloat>& vertices, std::vector<GLuint> indices, std::vector<glm::vec3>& axes)
{
	// TODO:
	// Solution 1: Loop through every 9 iterations instead of a get element so we effectively always get a 3 pair(?)

	int indicessize = indices.size()/sizeof(GLuint);
	//std::cout << "size:" << indicessize << std::endl;
	for (size_t i = 2; i < indicessize; i+=3)
	{
		int sci = static_cast<int>(i);
		int Index = GetElement(indices, indicessize, (sci - 2)) * 3;
		int Index2 = GetElement(indices, indicessize, (sci - 1)) * 3;
		int Index3 = GetElement(indices, indicessize, (sci)) * 3;

		//std::cout << indices[0] << ',' << Index << std::endl;

		glm::vec3 current(vertices[Index], vertices[Index + 1], vertices[Index + 2]);
		glm::vec3 next(vertices[Index2], vertices[Index2 + 1], vertices[Index2 + 2]);
		glm::vec3 nextnext(vertices[Index3], vertices[Index3 + 1], vertices[Index3 + 2]);

		glm::vec3 edge1 = next - current;
		glm::vec3 edge2 = nextnext - current;

		glm::vec3 normal = glm::normalize(glm::cross(edge1, edge2));

		axes.push_back(normal);
	}


	/*for (int i = 0; i < indicessize; i++)
	{
		int Index = indices[i] * 3;
		int Index2 = (indices[i + 1] * 3);
		int Index3 = (indices[i + 2] * 3);

		//std::cout << GetElement(vertices, 1) << "," << GetElement(vertices, vertices.size()+1) << '\n';
	
		
		glm::vec3 current(GetElement(vertices, Index), GetElement(vertices, Index + 1), GetElement(vertices, Index + 2));
		glm::vec3 next(GetElement(vertices, Index2), GetElement(vertices, Index2 + 1), GetElement(vertices, Index2 + 2));
		glm::vec3 nextnext(GetElement(vertices, Index3), GetElement(vertices, Index3 + 1), GetElement(vertices, Index3 + 2));

		glm::vec3 test(vertices[Index], vertices[Index + 1], vertices[Index + 2]);

		glm::vec3 edge1 = next - current;
		glm::vec3 edge2 = nextnext - current;

		// Calculate normal vector (axis) using cross product
		glm::vec3 normal = glm::normalize(glm::cross(edge1, edge2));

		//std::cout << Index << ',' << Index + 1 << ',' << Index + 2 << '\n';

		std::cout << test.x << ',' << test.y << ',' << test.z << '\n';

		axes.push_back(normal);
	}*/



	// Iterate over each face of the polygon
	/*for (size_t i = 0; i < vertices.size() / 3; ++i) {
		// Get current, next, and next-next vertices (forming edges)
		glm::vec3 current(vertices[i * 3], vertices[i * 3 + 1], vertices[i * 3 + 2]);
		glm::vec3 next(vertices[(i + 1) % (vertices.size() / 3) * 3], vertices[(i + 1) % (vertices.size() / 3) * 3 + 1], vertices[(i + 1) % (vertices.size() / 3) * 3 + 2]);
		glm::vec3 nextnext(vertices[(i + 2) % (vertices.size() / 3) * 3], vertices[(i + 2) % (vertices.size() / 3) * 3 + 1], vertices[(i + 2) % (vertices.size() / 3) * 3 + 2]);

		// Calculate edge vectors
		glm::vec3 edge1 = next - current;
		glm::vec3 edge2 = nextnext - current;

		// Calculate normal vector (axis) using cross product
		glm::vec3 normal = glm::normalize(glm::cross(edge1, edge2));

		// Add the normal vector (axis) to the list of axes
		axes.push_back(normal);
	}*/
}


std::tuple<float, float> Collider::ProjectVertices(std::vector<GLfloat> vertices, glm::vec3 axis)
{
	/*float min = INFINITY;
	float max = -INFINITY;*/

	float min = std::numeric_limits<float>::infinity();
	float max = -std::numeric_limits<float>::infinity();

	int Length = (vertices.size() / 3);
	for (int i = 0; i < Length; i++)
	{
		int CurrentIndex = i * 3;
		glm::vec3 One(vertices[CurrentIndex], vertices[CurrentIndex + 1], vertices[CurrentIndex + 2]);
		float Projection = glm::dot(One, axis);

		// std::cout << One.x << ',' << One.y << ',' << One.z << " is projecting onto axis:" << axis.x << ',' << axis.y << ',' << axis.z << std::endl;

		if (Projection < min) { min = Projection; }
		if (Projection > max) { max = Projection; }
	};

	return std::make_tuple(min, max);
}

float ProjectPointOnAxis(const glm::vec3& point, const glm::vec3& axis) {
	return glm::dot(point, glm::normalize(axis));
}

bool IntervalsOverlap(float MinA, float MaxA, float MinB, float MaxB) {
	//(MinA >= MaxB || MinB >= MaxA)
	return MinA <= MaxB && MinB <= MaxA;
}

/*
* Minkowski Difference formula that returns vector 3 instances of the points
std::vector<glm::vec3> MinkowskiDifference(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& other)
{
	std::vector<glm::vec3> Minkowski;
	int Length = (vertices.size() / 3);
	int OLength = (other.size() / 3);
	for (int i = 0; i < Length; i++)
	{
		int CurrentIndex = i * 3;
		glm::vec3 One(vertices[CurrentIndex], vertices[CurrentIndex + 1], vertices[CurrentIndex + 2]);
		for (int x = 0; x < OLength; x++)
		{
			int OtherIndex = x * 3;
			glm::vec3 Two(other[OtherIndex], other[OtherIndex + 1], other[OtherIndex + 2]);
			Minkowski.push_back(One - Two);
		};
	};

	return Minkowski;
};
*/

std::vector<GLfloat> MinkowskiDifference(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& other)
{
	std::vector<GLfloat> Minkowski;
	int Length = (vertices.size() / 3);
	int OLength = (other.size() / 3);
	for (int i = 0; i < Length; i++)
	{
		int CurrentIndex = i * 3;
		for (int x = 0; x < OLength; x++)
		{
			int OtherIndex = x * 3;
			for (int z = 0; z < 2; z++)
			{
				Minkowski.push_back(vertices[CurrentIndex + z] - other[OtherIndex + z]);
			}
		};
	};

	return Minkowski;
};

int ClosestAxisToOrigin(const std::vector<glm::vec3>& axes) {
	double MinDistance = std::numeric_limits<double>::max();
	int ClosestAxisIndex = -1;

	for (size_t i = 0; i < axes.size(); ++i) {
		double Dist = glm::distance(ORIGIN, axes[i]);
		if (Dist < MinDistance) {
			MinDistance = Dist;
			ClosestAxisIndex = static_cast<int>(i);
		}
	}

	return ClosestAxisIndex;
}

//------+Vertex on A+-+Vertex on B+-----
std::tuple<glm::vec3, glm::vec3> FindClosestPolyhedraPoints(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& other)
{
	std::tuple<glm::vec3,glm::vec3> Closest;
	float MinDistance = std::numeric_limits<float>::max();

	int Length = (vertices.size() / 3);
	int OLength = (other.size() / 3);
	for (int i = 0; i < Length; i++)
	{
		int CurrentIndex = i * 3;
		glm::vec3 One(vertices[CurrentIndex], vertices[CurrentIndex + 1], vertices[CurrentIndex + 2]);
		for (int x = 0; x < OLength; x++)
		{
			int OtherIndex = x * 3;
			glm::vec3 Two(other[OtherIndex], other[OtherIndex + 1], other[OtherIndex + 2]);
			
			float Distance = glm::distance(One, Two);
			if (Distance < MinDistance)
			{
				MinDistance = Distance;
				Closest = std::make_tuple(One,Two);
			}

		}
	}

	return Closest;
};

// TODO: make these take in all object class instances, and then get the transform through that instead of passing vertices.
/*glm::mat4 Transform(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& scale, const glm::mat4& parentTransform) {
	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
	glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), scale);

	// Combine translation, rotation, and scale matrices
	return parentTransform * translationMatrix * rotationMatrix * scaleMatrix;
}*/

glm::vec3 Support(Object*& obj, const glm::vec3& direction)
{
	std::vector<GLfloat> vertices = obj->ReturnTransformedVertices();
	glm::vec3 FurthestVertex(vertices[0], vertices[1], vertices[2]);
	float FurthestDistance = -INFINITY;
	//glm::vec4 vi(0, 0, 0, 1)
	//glm::vec4 vo;
	glm::vec3 vd;

	// TODO: fix this, make it take in objects
	//glm::mat4 transform = glm::translate(glm::mat4(1.0f), obj->Position) * glm::eulerAngleYXZ(obj->Rotation.y, obj->Rotation.x, obj->Rotation.z) * glm::scale(glm::mat4(1.0f), obj->Size);//(1.0f) //Transform(obj->Position, glm::quat(glm::radians(obj->Rotation)), obj->Size, glm::mat4(1.0f));

	int Length = vertices.size() / 3;
	for (int i = 0; i < Length; i++)
	{
		int CurrentIndex = i * 3;
		glm::vec3 v(vertices[CurrentIndex], vertices[CurrentIndex + 1], vertices[CurrentIndex + 2]);
		/*vi.x = v.x;
		vi.y = v.y;
		vi.z = v.z;

		vo = transform * vi;

		vd.x = vo.x / vo.w;
		vd.y = vo.y / vo.w;
		vd.z = vo.z / vo.w;*/

		float Distance = glm::dot(v, direction);
		if (Distance > FurthestDistance)
		{
			FurthestDistance = Distance;
			FurthestVertex = v;
		}
	}

	return FurthestVertex;
};
// Problem most likely resides in this, or support function. If I had to assume, we're getting the wrong points somehow?
glm::vec3 GetSupportPoint(Object*& obj, Object*& other, glm::vec3 direction)
{
	//std::cout << obj->Position.x << "," << obj->Position.y << "," << obj->Position.z << "&&" << other->Position.x << ',' << other->Position.y << ',' << other->Position.z << '\n';
	
	glm::vec3 Vertex = Support(obj, direction) - Support(other, -direction);
	return Vertex;
};


CollisionData Collider::SeparatingAxisTheorem(std::vector<GLfloat> Vertices, std::vector<GLuint> indices, std::vector<GLfloat> Other, std::vector<GLuint> oindices)
{
	// Make it so the vertices are obtained via the indices order instead of just whats next by indexing with a count
	// That way we get an actual CCW / CW direction of winding order.

	//std::cout << Vertices.size() / 3 << '\n';



	std::vector<glm::vec3> axes;
	CalculateAxes(Vertices, indices, axes);

	std::vector<glm::vec3> oaxes;
	CalculateAxes(Other, oindices, oaxes);

	glm::vec3 MinimumTranslationVector(0.0f, 0.0f, 0.0f);
	float Overlap = std::numeric_limits<float>::infinity();
	//glm::vec3 ContactPoint;
	CollisionData CD;
	CD.CollisionNormal = glm::vec3(0.0f, 0.0f, 0.0f);

	for (const auto& axis : axes)
	{
		std::tuple<float, float> A = ProjectVertices(Vertices, axis);
		std::tuple<float, float> B = ProjectVertices(Other, axis);

		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		//std::cout << axis.x << '\n';

		

		float O = std::min(MaxA, MaxB) - std::max(MinA, MinB);
		if (!IntervalsOverlap(MinA, MaxA, MinB, MaxB)) {
			//std::cout << "check1\n";
			// No overlap found on this axis, polygons are separated
			return CD;
		}
		else
			if (O < Overlap) {
				Overlap = O;
				MinimumTranslationVector = axis * O;
				//ContactPoint = axis * ((MinA > MinB) ? Overlap : -Overlap);
			}
	}

	for (const auto& axis : oaxes)
	{
		std::tuple<float, float> A = ProjectVertices(Vertices, axis);
		std::tuple<float, float> B = ProjectVertices(Other, axis);

		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		float O = std::min(MaxA, MaxB) - std::max(MinA, MinB);
		if (!IntervalsOverlap(MinA, MaxA, MinB, MaxB)) {
			//std::cout << "check1\n";
			// No overlap found on this axis, polygons are separated
			return CD;
		}
		else
			if (O < Overlap) {
				Overlap = O;
				MinimumTranslationVector = axis * O;
				//ContactPoint = axis * ((MinA > MinB) ? Overlap : -Overlap);
			}
	}

	// TODO:
	// We'll be using closest vertices to discern the collision point, basically what we'll do is iterate through all vertices on a given polyhedra, and then compare it to the other vertices on the other polyhedra, check the distances between all, and then
	// if there is a collision, those closest points ARE the collision points essentially. 
	
	//std::cout << "Collision detected!\n";
	//std::cout << "Overlap Axis:" << SmallestAxis.x << ',' << SmallestAxis.y << ',' << SmallestAxis.z << " multiplied by " << Overlap << '\n';
	
	// TODO: 
	// Implement EPA algorithm to find accurate collision points
	// The way we'd do this is by using the minkowksi difference to create a super shape of all the geometry of both shapes combined and then it'd essentially be offset by the two's points,
	// and if it contained the origin point at all, that means there is a definitive collision, because they have at least ONE point in common.
	// 
	// A better way of explaining how this works, is basically we have to find the closest face of the Minkowski's sum relative to the origin point, and then we can from there project the point onto that face, and check if it's within bounds? 
	// 
	// 
	// OR
	// 
	// Figure out the difference between p2p collision, and p2f (point to point & point to face), then just get the two closest points goether and that will be point to point collision, whereas point to face would be:
	// 1.) the initial point
	// 2.) projection of vertex onto the face!
	// The projection would just give us the point on the face itself so if it was like in the middle we'd basically have a coordinate as to where it'd be from that axis.
	//
	// EPA might be more accurate, and probably more computational in the end, but either or works. I think you should personally try EPA, though, as the other method seems a bit lazy and hard coded.

	//std::tuple<glm::vec3, glm::vec3> ClosestPoints = FindClosestPolyhedraPoints(Vertices, Other);
	
	
	//float Distance = ProjectPointOnAxis(glm::vec3(0, 0, 0), Axis);
	CD.CollisionNormal = glm::normalize(MinimumTranslationVector);
	CD.Penetration = Overlap;

	return CD;

}
CollisionData Collider::GilbertJohnsonKeerthi(Object*& obj, Object*& other)
{
	//std::vector<GLfloat> Vertices = obj->ReturnTransformedVertices();
	//std::vector<GLfloat> Other = other->ReturnTransformedVertices();
	CollisionData CD;
	CD.CollisionNormal = glm::vec3(0.0f, 0.0f, 0.0f);
	CD.Colliding = false;

	glm::vec3 Direction(0.0f, 0.0f, 0.0f);//glm::normalize(glm::sphericalRand(1.0f));
	//glm::vec3 SupportPoint = SupportPoint(Vertices, Direction) - SupportPoint(Other, -Direction);
	Simplex simplex;

	//Direction = -simplex.Points.back();
	for (int i = 0; i < 20; i++)
	{
		std::vector<glm::vec3> Points = simplex.Points;
		switch (Points.size())
		{
		case 0:
			Direction = (other->Position - obj->Position);
			break;
		case 1:
			Direction = -Direction;
			break;
		case 2:
			glm::vec3 ae = Points[1] - Points[0];
			glm::vec3 tmp = glm::cross(ae, -Points[0]);
			Direction = -glm::cross(ae, tmp);
			break;
		case 3:
			glm::vec3 ac = Points[2] - Points[0];
			glm::vec3 ab = Points[1] - Points[0];
			Direction = glm::cross(ac, ab);
			//Direction = -glm::triangleNormal(Points[0], Points[1], Points[2]);
			

			glm::vec3 a0 = -Points[0];
			if (glm::dot(Direction, a0) < 0) Direction *= -1;
			break;
		case 4:
			glm::vec3 da = Points[3] - Points[0];
			glm::vec3 db = Points[3] - Points[1];
			glm::vec3 dc = Points[3] - Points[2];
			glm::vec3 d = -Points[3];

			//glm::vec3 ao = glm::vec3(0, 0, 0) - Points[0];

			//p0 = red, p1 = yellow, p2 = white, p3 = purple
			glm::vec3 ABDNormal = glm::cross(da, db);
			glm::vec3 BCDNormal = glm::cross(db, dc);
			glm::vec3 CADNormal = glm::cross(dc, da);

			//std::cout << glm::dot(ABDNormal, d) << "|" << glm::dot(BCDNormal, d) << "|" << glm::dot(CADNormal, d) << '\n';
			if (glm::dot(ABDNormal, d) > 0)
			{
				simplex.Points.erase(simplex.Points.begin() + 2);
				Direction = ABDNormal;
			}
			else if (glm::dot(BCDNormal, d) > 0)
			{
				simplex.Points.erase(simplex.Points.begin());
				Direction = BCDNormal;
			}
			else if (glm::dot(CADNormal, d) > 0)
			{
				simplex.Points.erase(simplex.Points.begin() + 1);
				Direction = CADNormal;
			}
			else
			{
				//obj->Color = glm::vec3(0.0, 1.0f, 0.0f);
				//other->Color = glm::vec3(0.0f, 1.0f, 0.0f);
				//std::cout << "Contains origin\n";
				CD.Colliding = true;
				CD.CollisionNormal = Direction;
				CD.SimplexInstance = simplex;
				Collider::ExpandingPolytopeAlgorithm(obj, other, CD);
				return CD;
			}
			break;
		}

		glm::vec3 SupportPoint = GetSupportPoint(obj, other, Direction);
		simplex.Points.push_back(SupportPoint);

		if (!CD.Colliding && glm::dot(Direction, SupportPoint) < 0) {
			CD.Colliding = false;
			break;
		}
	}

	return CD;
	/*std::vector<GLfloat> MinkowskiSum = MinkowskiDifference(Vertices, Other);
float SizeofMinkowskiSum = MinkowskiSum.size() / 3;
std::vector<glm::vec3> MinkowskiAxes;



// mock indices, to represent the new geometric 'simplex'.
std::vector<GLuint> MinkowskiIndices;
MinkowskiIndices.resize(SizeofMinkowskiSum);
for (int i = 0; i < SizeofMinkowskiSum; i++)
{
	MinkowskiIndices[i] = i;
}

CalculateAxes(MinkowskiSum, MinkowskiIndices, MinkowskiAxes);
int Index = ClosestAxisToOrigin(MinkowskiAxes);
glm::vec3 Axis = MinkowskiAxes[Index];*/
}
void Collider::ExpandingPolytopeAlgorithm(Object*& obj, Object*& other, CollisionData& data)
{
	Simplex& simplex = data.SimplexInstance;
	std::vector<glm::vec3> Points = simplex.Points;
	/*std::vector<glm::vec3> Faces;

	for (int i = 0; i < Points.size(); i++)
	{
		glm::vec3 P0 = Points[GetElement(Points, Points.size(), i)];
		glm::vec3 P1 = Points[GetElement(Points, Points.size(), i + 1)];
		glm::vec3 P2 = Points[GetElement(Points, Points.size(), i + 2)];

		glm::vec3 Edge = P1 - P0;
		glm::vec3 Edge2 = P2 - P0;

		glm::vec3 Normal = glm::cross(Edge, Edge2);
		Faces.push_back(Normal);
	}*/


	// TODO: Get points that are close to the closest face, just project and check if they're under a certain distance? and then gather those points.
	glm::vec3 ClosestFace = glm::normalize(glm::cross(Points[1] - Points[0], Points[2] - Points[0]));
	glm::vec3 SupportPoint = Support(other, -ClosestFace) - Support(obj, ClosestFace);
	float Penetration = glm::dot(SupportPoint, ClosestFace);
	glm::vec3 CollisionPoint = ClosestFace * Penetration;

	float MaxDistance = std::numeric_limits<float>::max();
	for (int i = 0; i < Points.size(); i++)
	{
		glm::vec3 SampledPoint = Points[i] + ClosestFace * 0.1f;

		float Distance = glm::length(SampledPoint - Support(obj, ClosestFace));

		if (Distance < MaxDistance)
		{
			CollisionPoint = SampledPoint;
			MaxDistance = Distance;
		}
	}


	data.Point = CollisionPoint;
	data.CollisionNormal = ClosestFace;
	data.Penetration = Penetration;
}

/*
Boolean return

bool Collider::IntersectPolygons(std::vector<GLfloat> Vertices, std::vector<GLuint> indices, std::vector<GLfloat> Other, std::vector<GLuint> oindices)
{
	// Make it so the vertices are obtained via the indices order instead of just whats next by indexing with a count
	// That way we get an actual CCW / CW direction of winding order.

	//std::cout << Vertices.size() / 3 << '\n';



	std::vector<glm::vec3> axes;
	CalculateAxes(Vertices, indices, axes);

	std::vector<glm::vec3> oaxes;
	CalculateAxes(Other, oindices, oaxes);


	for (const auto& axis : axes)
	{
		std::tuple<float, float> A = ProjectVertices(Vertices, axis);
		std::tuple<float, float> B = ProjectVertices(Other, axis);

		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		//std::cout << axis.x << '\n';

		if (!IntervalsOverlap(MinA, MaxA, MinB, MaxB)) {
			//std::cout << "check1\n";
			// No overlap found on this axis, polygons are separated
			return false;
		}
	}

	for (const auto& axis : oaxes)
	{
		std::tuple<float, float> A = ProjectVertices(Vertices, axis);
		std::tuple<float, float> B = ProjectVertices(Other, axis);

		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		if (!IntervalsOverlap(MinA, MaxA, MinB, MaxB)) {
			//std::cout << "check2\n";
			// No overlap found on this axis, polygons are separated
			return false;
		}
	}


	std::cout << "Collision detected!\n";

	return true;

}


*/
/*
MTV translation detection
glm::vec3 Collider::IntersectPolygons(std::vector<GLfloat> Vertices, std::vector<GLuint> indices, std::vector<GLfloat> Other, std::vector<GLuint> oindices)
{
	// Make it so the vertices are obtained via the indices order instead of just whats next by indexing with a count
	// That way we get an actual CCW / CW direction of winding order.

	//std::cout << Vertices.size() / 3 << '\n';



	std::vector<glm::vec3> axes;
	CalculateAxes(Vertices, indices, axes);

	std::vector<glm::vec3> oaxes;
	CalculateAxes(Other, oindices, oaxes);

	glm::vec3 MinimumTranslationVector(0,0,0);
	float Overlap = std::numeric_limits<float>::infinity();

	for (const auto& axis : axes)
	{
		std::tuple<float, float> A = ProjectVertices(Vertices, axis);
		std::tuple<float, float> B = ProjectVertices(Other, axis);

		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		//std::cout << axis.x << '\n';

		float O = std::min(MaxA, MaxB) - std::max(MinA, MinB);
		if (!IntervalsOverlap(MinA, MaxA, MinB, MaxB)) {
			//std::cout << "check1\n";
			// No overlap found on this axis, polygons are separated
			return glm::vec3();
		}
		else if (O < Overlap) {
			Overlap = O;
			MinimumTranslationVector = axis * O;
		}
	}

	for (const auto& axis : oaxes)
	{
		std::tuple<float, float> A = ProjectVertices(Vertices, axis);
		std::tuple<float, float> B = ProjectVertices(Other, axis);

		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		float O = std::min(MaxA, MaxB) - std::max(MinA, MinB);
		if (!IntervalsOverlap(MinA, MaxA, MinB, MaxB)) {
			//std::cout << "check1\n";
			// No overlap found on this axis, polygons are separated
			return glm::vec3();
		}
		else if (O < Overlap) {
			Overlap = O;
			MinimumTranslationVector = axis * O;
		}
	}


	std::cout << "Collision detected!\n";
	//std::cout << "Overlap Axis:" << SmallestAxis.x << ',' << SmallestAxis.y << ',' << SmallestAxis.z << " multiplied by " << Overlap << '\n';


	return MinimumTranslationVector;

}

*/
/*bool Collider::IntersectPolygons(std::vector<GLfloat> Vertices, std::vector<GLfloat> Other)
{
	float Depth = INFINITY;
	glm::vec3 Normal;

	int ALength = (Vertices.size() / 3);
	for (int i = 0; i < ALength; i++)
	{
		//(Index + Offset) % Vertices.size();


		int CurrentIndex = i * 3;
		int NextIndex = ((i + 1) * 3);
		int NextNextIndex = ((i + 2) * 3);


		// Get current and next vertices
		glm::vec3 Current(GetElement(Vertices, CurrentIndex), GetElement(Vertices, CurrentIndex+1), GetElement(Vertices, CurrentIndex + 2));
		glm::vec3 Next(GetElement(Vertices, NextIndex), GetElement(Vertices, NextIndex + 1), GetElement(Vertices, NextIndex + 2));
		glm::vec3 NextNext(GetElement(Vertices, NextNextIndex), GetElement(Vertices, NextNextIndex + 1), GetElement(Vertices, NextNextIndex + 2));

		// Calculate edge vector
		glm::vec3 Edge = Next - Current;
		glm::vec3 NextEdge = NextNext - Next;


		// Calculate normal vector (perpendicular to edge)
		glm::vec3 Axis = glm::normalize(glm::cross(Edge, NextEdge));

		//std::cout << Axis.x << ',' << Axis.y << ',' << Axis.z << '\n';

		std::tuple<float,float> A = ProjectVertices(Vertices, Axis);
		std::tuple<float,float> B = ProjectVertices(Other, Axis);
		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;


		// Next, create a function that iterates through all the vertices of our mesh.
		// When this happens, it should be projecting the vertex onto the axis, and that'll be our new bound. Then we can compare with the other shape with the same function.

		// std::cout << MinA << ',' << MaxA << " | " << MinB << ',' << MaxB << std::endl;

		//std::cout << bool(MinA >= MaxB) << "," << bool(MinB >= MaxA) << '\n';

		if (MinA >= MaxB || MinB >= MaxA)
		{
			return false;
		}

		float AxisDepth = std::min(MaxB - MinA, MaxA - MinB);

		if (AxisDepth < Depth)
		{
			Depth = AxisDepth;
			Normal = Axis;
		}

	}

	int BLength = (Other.size() / 3);
	for (int i = 0; i < BLength; i++)
	{
		int CurrentIndex = i * 3;
		int NextIndex = ((i + 1) * 3);
		int NextNextIndex = ((i + 2) * 3);

		// Get current and next vertices
		glm::vec3 Current(GetElement(Other, CurrentIndex), GetElement(Other, CurrentIndex + 1), GetElement(Other, CurrentIndex + 2));
		glm::vec3 Next(GetElement(Other, NextIndex), GetElement(Other, NextIndex + 1), GetElement(Other, NextIndex + 2));
		glm::vec3 NextNext(GetElement(Other, NextNextIndex), GetElement(Other, NextNextIndex + 1), GetElement(Other, NextNextIndex + 2));

		// Calculate edge vector
		glm::vec3 Edge = Next - Current;
		glm::vec3 NextEdge = NextNext - Next;


		// Calculate normal vector (perpendicular to edge)
		glm::vec3 Axis = glm::normalize(glm::cross(Edge, NextEdge));

		std::tuple<float, float> A = ProjectVertices(Vertices, Axis);
		std::tuple<float, float> B = ProjectVertices(Other, Axis);
		float MinA, MaxA;
		std::tie(MinA, MaxA) = A;

		float MinB, MaxB;
		std::tie(MinB, MaxB) = B;

		// Next, create a function that iterates through all the vertices of our mesh.
		// When this happens, it should be projecting the vertex onto the axis, and that'll be our new bound. Then we can compare with the other shape with the same function.



		if (MinA >= MaxB || MinB >= MaxA)
		{
			return false;
		}

		float AxisDepth = std::min(MaxB - MinA, MaxA - MinB);

		if (AxisDepth < Depth)
		{
			Depth = AxisDepth;
			Normal = Axis;
		}

	}

	// iterate through all of axes and check if there's any separation between them and if there isn't, then collision?
	// When projecting them onto planes, check if they're colliding with a simpel AABB check as they become 3D, think of it as using the shadows and the axes are just the projection from where the light is!

	std::cout << "Collision" << std::endl;

	return true;
}*/

