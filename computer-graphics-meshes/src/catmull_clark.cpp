#include "catmull_clark.h"
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>

void catmull_clark(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const int num_iters,
  Eigen::MatrixXd & SV,
  Eigen::MatrixXi & SF)
{
  ////////////////////////////////////////////////////////////////////////////
  SV = V;
  SF = F;

  for (int iteration = 0; iteration < num_iters; iteration++)
  {
    const int numVertices = SV.rows();
    const int numFaces = SF.rows();

    Eigen::MatrixXd facePoints(numFaces, 3);
    for (int faceIndex = 0; faceIndex < numFaces; faceIndex++)
    {
      Eigen::RowVector3d vertex0 = SV.row(SF(faceIndex, 0));
      Eigen::RowVector3d vertex1 = SV.row(SF(faceIndex, 1));
      Eigen::RowVector3d vertex2 = SV.row(SF(faceIndex, 2));
      Eigen::RowVector3d vertex3 = SV.row(SF(faceIndex, 3));
      facePoints.row(faceIndex) = 0.25 * (vertex0 + vertex1 + vertex2 + vertex3);
    }

    auto makeEdgeKey = [](int vertexA, int vertexB) -> long long {
      if (vertexA > vertexB) std::swap(vertexA, vertexB);
      return ((static_cast<long long>(vertexA) << 32) ^ static_cast<long long>(vertexB));
    };

    std::unordered_map<long long, int> edgeToNewIndex;
    std::unordered_map<long long, std::pair<int, int>> edgeToAdjacentFaces;
    std::vector<Eigen::RowVector3d> edgePoints;
    edgePoints.reserve(numFaces * 2);

    for (int faceIndex = 0; faceIndex < numFaces; faceIndex++)
    {
      int a = SF(faceIndex, 0);
      int b = SF(faceIndex, 1);
      int c = SF(faceIndex, 2);
      int d = SF(faceIndex, 3);

      long long abKey = makeEdgeKey(a, b);
      long long bcKey = makeEdgeKey(b, c);
      long long cdKey = makeEdgeKey(c, d);
      long long daKey = makeEdgeKey(d, a);

      std::pair<int, int> emptyPair(-1, -1);

      if (edgeToAdjacentFaces.find(abKey) == edgeToAdjacentFaces.end())
        edgeToAdjacentFaces[abKey] = std::make_pair(faceIndex, -1);
      else
        edgeToAdjacentFaces[abKey].second = faceIndex;

      if (edgeToAdjacentFaces.find(bcKey) == edgeToAdjacentFaces.end())
        edgeToAdjacentFaces[bcKey] = std::make_pair(faceIndex, -1);
      else
        edgeToAdjacentFaces[bcKey].second = faceIndex;

      if (edgeToAdjacentFaces.find(cdKey) == edgeToAdjacentFaces.end())
        edgeToAdjacentFaces[cdKey] = std::make_pair(faceIndex, -1);
      else
        edgeToAdjacentFaces[cdKey].second = faceIndex;

      if (edgeToAdjacentFaces.find(daKey) == edgeToAdjacentFaces.end())
        edgeToAdjacentFaces[daKey] = std::make_pair(faceIndex, -1);
      else
        edgeToAdjacentFaces[daKey].second = faceIndex;
    }

    for (std::pair<const long long, std::pair<int, int>> edgeInfo : edgeToAdjacentFaces)
    {
      long long key = edgeInfo.first;
      int vertexA = static_cast<int>(key >> 32);
      int vertexB = static_cast<int>(key & 0xffffffff);
      int leftFaceIndex = edgeInfo.second.first;
      int rightFaceIndex = edgeInfo.second.second;

      Eigen::RowVector3d pointA = SV.row(vertexA);
      Eigen::RowVector3d pointB = SV.row(vertexB);
      Eigen::RowVector3d edgePoint;

      if (rightFaceIndex == -1)
      {
        edgePoint = 0.5 * (pointA + pointB);
      }
      else
      {
        edgePoint = 0.25 * (pointA + pointB + facePoints.row(leftFaceIndex) + facePoints.row(rightFaceIndex));
      }

      int newIndex = static_cast<int>(edgePoints.size());
      edgePoints.push_back(edgePoint);
      edgeToNewIndex[key] = newIndex;
    }

    std::vector<std::vector<int>> vertexToFaces(numVertices);
    std::vector<std::vector<int>> vertexNeighbors(numVertices);
    std::vector<int> boundaryCount(numVertices, 0);

    for (int faceIndex = 0; faceIndex < numFaces; faceIndex++)
    {
      int a = SF(faceIndex, 0);
      int b = SF(faceIndex, 1);
      int c = SF(faceIndex, 2);
      int d = SF(faceIndex, 3);

      vertexToFaces[a].push_back(faceIndex);
      vertexToFaces[b].push_back(faceIndex);
      vertexToFaces[c].push_back(faceIndex);
      vertexToFaces[d].push_back(faceIndex);

      vertexNeighbors[a].push_back(b);
      vertexNeighbors[b].push_back(c);
      vertexNeighbors[c].push_back(d);
      vertexNeighbors[d].push_back(a);
      vertexNeighbors[b].push_back(a);
      vertexNeighbors[c].push_back(b);
      vertexNeighbors[d].push_back(c);
      vertexNeighbors[a].push_back(d);

      long long abKey = makeEdgeKey(a, b);
      long long bcKey = makeEdgeKey(b, c);
      long long cdKey = makeEdgeKey(c, d);
      long long daKey = makeEdgeKey(d, a);

      if (edgeToAdjacentFaces[abKey].second == -1) { boundaryCount[a]++; boundaryCount[b]++; }
      if (edgeToAdjacentFaces[bcKey].second == -1) { boundaryCount[b]++; boundaryCount[c]++; }
      if (edgeToAdjacentFaces[cdKey].second == -1) { boundaryCount[c]++; boundaryCount[d]++; }
      if (edgeToAdjacentFaces[daKey].second == -1) { boundaryCount[d]++; boundaryCount[a]++; }
    }

    Eigen::MatrixXd updatedVertices(numVertices, 3);
    for (int vertexIndex = 0; vertexIndex < numVertices; vertexIndex++)
    {
      if (boundaryCount[vertexIndex] > 0)
      {
        std::vector<int> boundaryNeighbors;
        for (int neighbor : vertexNeighbors[vertexIndex])
        {
          long long edgeKey = makeEdgeKey(vertexIndex, neighbor);
          if (edgeToAdjacentFaces.find(edgeKey) != edgeToAdjacentFaces.end() &&
              edgeToAdjacentFaces[edgeKey].second == -1)
          {
            boundaryNeighbors.push_back(neighbor);
          }
        }

        if (boundaryNeighbors.size() >= 2)
        {
          Eigen::RowVector3d P = SV.row(vertexIndex);
          Eigen::RowVector3d neighbor1 = SV.row(boundaryNeighbors[0]);
          Eigen::RowVector3d neighbor2 = SV.row(boundaryNeighbors[1]);
          updatedVertices.row(vertexIndex) = 0.125 * (4.0 * P + 2.0 * neighbor1 + 2.0 * neighbor2);
        }
        else
        {
          updatedVertices.row(vertexIndex) = SV.row(vertexIndex);
        }
      }
      else
      {
        int valence = static_cast<int>(vertexToFaces[vertexIndex].size());
        Eigen::RowVector3d averageFacePoints(0, 0, 0);
        for (int faceId = 0; faceId < valence; faceId++)
        {
          int faceIndex = vertexToFaces[vertexIndex][faceId];
          averageFacePoints += facePoints.row(faceIndex);
        }
        if (valence > 0)
        {
          averageFacePoints /= static_cast<double>(valence);
        }

        Eigen::RowVector3d averageEdgeMidpoints(0, 0, 0);
        int numNeighbors = static_cast<int>(vertexNeighbors[vertexIndex].size());
        for (int i = 0; i < numNeighbors; i++)
        {
          int neighborIndex = vertexNeighbors[vertexIndex][i];
          averageEdgeMidpoints += 0.5 * (SV.row(vertexIndex) + SV.row(neighborIndex));
        }
        if (numNeighbors > 0)
        {
          averageEdgeMidpoints /= static_cast<double>(numNeighbors);
        }

        Eigen::RowVector3d P = SV.row(vertexIndex);
        updatedVertices.row(vertexIndex) =
          (averageFacePoints + 2.0 * averageEdgeMidpoints + (static_cast<double>(valence) - 3.0) * P) /
          static_cast<double>(valence > 0 ? valence : 1);
      }
    }

    const int numEdges = static_cast<int>(edgePoints.size());
    Eigen::MatrixXd nextVertices(numVertices + numEdges + numFaces, 3);
    for (int i = 0; i < numVertices; i++)
      nextVertices.row(i) = updatedVertices.row(i);
    for (int i = 0; i < numEdges; i++)
      nextVertices.row(numVertices + i) = edgePoints[i];
    for (int i = 0; i < numFaces; i++)
      nextVertices.row(numVertices + numEdges + i) = facePoints.row(i);

    Eigen::MatrixXi nextFaces(4 * numFaces, 4);
    for (int faceIndex = 0; faceIndex < numFaces; faceIndex++)
    {
      int a = SF(faceIndex, 0);
      int b = SF(faceIndex, 1);
      int c = SF(faceIndex, 2);
      int d = SF(faceIndex, 3);

      long long abKey = makeEdgeKey(a, b);
      long long bcKey = makeEdgeKey(b, c);
      long long cdKey = makeEdgeKey(c, d);
      long long daKey = makeEdgeKey(d, a);

      int edgeAB = numVertices + edgeToNewIndex[abKey];
      int edgeBC = numVertices + edgeToNewIndex[bcKey];
      int edgeCD = numVertices + edgeToNewIndex[cdKey];
      int edgeDA = numVertices + edgeToNewIndex[daKey];
      int faceCenter = numVertices + numEdges + faceIndex;

      nextFaces.row(4 * faceIndex + 0) << a, edgeAB, faceCenter, edgeDA;
      nextFaces.row(4 * faceIndex + 1) << b, edgeBC, faceCenter, edgeAB;
      nextFaces.row(4 * faceIndex + 2) << c, edgeCD, faceCenter, edgeBC;
      nextFaces.row(4 * faceIndex + 3) << d, edgeDA, faceCenter, edgeCD;
    }

    SV.swap(nextVertices);
    SF.swap(nextFaces);
  }
  ////////////////////////////////////////////////////////////////////////////
}
