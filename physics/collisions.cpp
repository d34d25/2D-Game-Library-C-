#include "collisions.h"
#include <iostream>

bool AABBvsAABB(const Shapes::Rectangle& boxA, const Shapes::Rectangle& boxB)
{
    return (
        boxA.x < boxB.x + boxB.width &&
        boxA.x + boxA.width > boxB.x &&
        boxA.y < boxB.y + boxB.height &&
        boxA.y + boxA.height > boxB.y
        );
}

bool PointVsRect(const Vector2D& point, const Shapes::Rectangle& box)
{
    return   point.x >= box.x && point.x <= box.x + box.width &&
        point.y >= box.y && point.y <= box.y + box.height;
}

CollisionResult SAT(const RigidBody& bodyA, const RigidBody& bodyB)
{
    CollisionResult result = {};

    float depth = INFINITY;

    Vector2D normal = { 0.0f,0.0f };
    Vector2D axis = { 0.0f,0.0f };
    Vector2D edge = { 0.0f,0.0f };

    const vector<Vector2D>& worldVerticesA = bodyA.GetTransformedVertices();
    const vector<Vector2D>& worldVerticesB = bodyB.GetTransformedVertices();

    Projection projectedVertexA = { 0.0f,0.0f };
    Projection projectedVertexB = { 0.0f,0.0f };

    float minA, minB, maxA, maxB;

    for (int i = 0; i < worldVerticesA.size(); i++)
    {
        Vector2D va = worldVerticesA[i];
        Vector2D vb = worldVerticesA[(i + 1) % worldVerticesA.size()];

        edge = SubtractVectors(vb, va);

        axis.x = -edge.y;
        axis.y = edge.x;

        axis = NormalizeVector(axis);

        projectedVertexA = ProjectVertices(worldVerticesA, axis);
        projectedVertexB = ProjectVertices(worldVerticesB, axis);

        minA = projectedVertexA.min;
        maxA = projectedVertexA.max;

        minB = projectedVertexB.min;
        maxB = projectedVertexB.max;

        if (minA >= maxB || minB >= maxA)
        {
            result.collision = false;
            return result;
        }

        float axisDepth = m_min(maxB - minA, maxA - minB);

        if (axisDepth < depth)
        {
            depth = axisDepth;
            normal.x = axis.x;
            normal.y = axis.y;
        }
    }

    for (int i = 0; i < worldVerticesB.size(); i++)
    {
        Vector2D va = worldVerticesB[i];
        Vector2D vb = worldVerticesB[(i + 1) % worldVerticesB.size()];

        edge = SubtractVectors(vb, va);

        axis.x = -edge.y;
        axis.y = edge.x;

        axis = NormalizeVector(axis);

        projectedVertexA = ProjectVertices(worldVerticesA, axis);
        projectedVertexB = ProjectVertices(worldVerticesB, axis);

        minA = projectedVertexA.min;
        maxA = projectedVertexA.max;

        minB = projectedVertexB.min;
        maxB = projectedVertexB.max;

        if (minA >= maxB || minB >= maxA)
        {
            result.collision = false;
            return result;
        }

        float axisDepth = m_min(maxB - minA, maxA - minB);

        if (axisDepth < depth)
        {
            depth = axisDepth;
            normal.x = axis.x;
            normal.y = axis.y;
        }
    }

    Vector2D direction = SubtractVectors(bodyB.transform->position, bodyA.transform->position);

    if (DotProduct(direction, normal) < 0.0f)
    {
        normal.x = -normal.x;
        normal.y = -normal.y;
    }

    result.normal = normal;
    result.depth = depth;
    result.collision = true;

    return result;
}

CollisionResult CircleVsPolygon(const RigidBody& bodyA, const RigidBody& bodyB)
{
    CollisionResult result = {};

    float depth = INFINITY;

    Vector2D normal = { 0.0f,0.0f };
    Vector2D axis = { 0.0f,0.0f };
    Vector2D edge = { 0.0f,0.0f };

    Vector2D circleCenter = bodyA.transform->position;
    float circleRadius = bodyA.radius;

    Vector2D polygonCenter = bodyB.transform->position;
    const vector<Vector2D>& worldVerticesB = bodyB.GetTransformedVertices();

    float minA, minB, maxA, maxB;

    for (int i = 0; i < worldVerticesB.size(); i++)
    {
        Vector2D va = worldVerticesB[i];
        Vector2D vb = worldVerticesB[(i + 1) % worldVerticesB.size()];

        edge = SubtractVectors(vb, va);

        axis.x = -edge.y;
        axis.y = edge.x;

        axis = NormalizeVector(axis);

        Projection projectedVertexB = ProjectVertices(worldVerticesB, axis);
        Projection projectedCircle = ProjectCircle(circleCenter, circleRadius, axis);

        minA = projectedVertexB.min;
        maxA = projectedVertexB.max;

        minB = projectedCircle.min;
        maxB = projectedCircle.max;

        if (minA >= maxB || minB >= maxA)
        {
            result.collision = false;
            return result;
        }

        float axisDepth = m_min(maxB - minA, maxA - minB);

        if (axisDepth < depth)
        {
            depth = axisDepth;
            normal.x = axis.x;
            normal.y = axis.y;
        }
    }

    int cpIndex = ClosestPointOnPolygon(circleCenter, worldVerticesB);

    Vector2D cp = worldVerticesB[cpIndex];

    axis = SubtractVectors(cp, circleCenter);
    axis = NormalizeVector(axis);

    Projection projectedVertex = ProjectVertices(worldVerticesB, axis);
    Projection projectedCircle = ProjectCircle(circleCenter, circleRadius, axis);

    minA = projectedVertex.min;
    maxA = projectedVertex.max;

    minB = projectedCircle.min;
    maxB = projectedCircle.max;

    if (minA >= maxB || minB >= maxA)
    {
        result.collision = false;
        return result;
    }

    float axisDepth = m_min(maxB - minA, maxA - minB);

    if (axisDepth < depth)
    {
        depth = axisDepth;
        normal.x = axis.x;
        normal.y = axis.y;
    }

    Vector2D direction = SubtractVectors(polygonCenter, circleCenter);

    if (DotProduct(direction, normal) > 0.0f)
    {
        normal.x = -normal.x;
        normal.y = -normal.y;
    }

    result.normal = normal;
    result.depth = depth;
    result.collision = true;

    return result;
}

CollisionResult CircleVsCircle(const RigidBody& bodyA, const RigidBody& bodyB)
{
    CollisionResult result = {};

    if (!bodyA.IsCircle() || !bodyB.IsCircle())
    {
        result.collision = false;
        return result;
    }

    float depth = INFINITY;

    Vector2D normal = { 0.0f,0.0f };

    Vector2D circleCenterA = bodyA.transform->position;
    Vector2D circleCenterB = bodyB.transform->position;

    float circleRadiusA = bodyA.radius;
    float circleRadiusB = bodyB.radius;

    float dist = DistanceVector(circleCenterB, circleCenterA);

    float radii = circleRadiusA + circleRadiusB;

    if (dist >= radii)
    {
        result.collision = false;
        return result;
    }

    normal = SubtractVectors(circleCenterB, circleCenterA);
    normal = NormalizeVector(normal);

    depth = radii - dist;

    result.collision = true;
    result.normal = normal;
    result.depth = depth;

    return result;
}

ContactInfo FindContactPoints(const RigidBody& bodyA, const RigidBody& bodyB)
{
    ContactInfo contactInfo = {};

    if (!bodyA.IsCircle() && !bodyB.IsCircle())
    {
        contactInfo = ContactPointsPolygon(bodyA, bodyB);
    }
    else if (bodyA.IsCircle() && bodyB.IsCircle())
    {
        contactInfo = ContactPointsCircle(bodyA, bodyB);
    }
    else if (!bodyA.IsCircle() && bodyB.IsCircle())
    {
        contactInfo = ContactPointsPolygonCircle(bodyA, bodyB);
    }
    else if (bodyA.IsCircle() && !bodyB.IsCircle())
    {
        contactInfo = ContactPointsPolygonCircle(bodyB, bodyA);
    }

    return contactInfo;
}

ContactInfo ContactPointsPolygon(const RigidBody& bodyA, const RigidBody& bodyB)
{
    ContactInfo contactInfo = {};

    contactInfo.contact1 = { 0.0f,0.0f };
    contactInfo.contact2 = { 0.0f,0.0f };
    contactInfo.contactCount = 0;

    const vector<Vector2D>& worldVerticesA = bodyA.GetTransformedVertices();
    const vector<Vector2D>& worldVerticesB = bodyB.GetTransformedVertices();

    float minDistSq = INFINITY;

    for (int i = 0; i < worldVerticesA.size(); i++)
    {
        const Vector2D& p = worldVerticesA[i];

        for (int j = 0; j < worldVerticesB.size(); j++)
        {
            const Vector2D& va = worldVerticesB[j];
            const Vector2D& vb = worldVerticesB[(j + 1) % worldVerticesB.size()];

            ClosestPointInfo pointSegDist = PointSegmentDistance(p, va, vb);

            float distSq = pointSegDist.distanceSq;

            const Vector2D& cp = pointSegDist.closestPoint;

            if (AlmostEqualNumber(distSq, minDistSq))
            {
                if (!AlmostEqualVector(cp, contactInfo.contact1))
                {
                    contactInfo.contact2 = cp;
                    contactInfo.contactCount = 2;
                }
            }
            else if (distSq < minDistSq)
            {
                minDistSq = distSq;
                contactInfo.contact1 = cp;
                contactInfo.contactCount = 1;
            }
        }
    }

    for (int i = 0; i < worldVerticesB.size(); i++)
    {
        const Vector2D& p = worldVerticesB[i];

        for (int j = 0; j < worldVerticesA.size(); j++)
        {
            const Vector2D& va = worldVerticesA[j];
            const Vector2D& vb = worldVerticesA[(j + 1) % worldVerticesA.size()];

            ClosestPointInfo pointSegDist = PointSegmentDistance(p, va, vb);

            float distSq = pointSegDist.distanceSq;

            const Vector2D& cp = pointSegDist.closestPoint;

            if (AlmostEqualNumber(distSq, minDistSq))
            {
                if (!AlmostEqualVector(cp, contactInfo.contact1))
                {
                    contactInfo.contact2 = cp;
                    contactInfo.contactCount = 2;
                }
            }
            else if (distSq < minDistSq)
            {
                minDistSq = distSq;
                contactInfo.contact1 = cp;
                contactInfo.contactCount = 1;
            }
        }
    }

    return contactInfo;
}

ContactInfo ContactPointsPolygonCircle(const RigidBody& bodyA, const RigidBody& bodyB)
{
    ContactInfo contactInfo = {};

    contactInfo.contact1 = { 0.0f,0.0f };
    contactInfo.contact2 = { 0.0f,0.0f };
    contactInfo.contactCount = 0;

    const vector<Vector2D>& worldVerticesA = bodyA.GetTransformedVertices();

    Vector2D circleCenter = bodyB.transform->position;

    float minDistSq = INFINITY;

    Vector2D cp = { 0.0f,0.0f };

    for (int i = 0; i < worldVerticesA.size(); i++)
    {
        Vector2D va = worldVerticesA[i];
        Vector2D vb = worldVerticesA[(i + 1) % worldVerticesA.size()];

        ClosestPointInfo pointSegDist = PointSegmentDistance(circleCenter, va, vb);

        if (pointSegDist.distanceSq < minDistSq)
        {
            minDistSq = pointSegDist.distanceSq;
            cp = pointSegDist.closestPoint;
        }
    }

    contactInfo.contact1 = cp;
    contactInfo.contactCount = 1;

    return contactInfo;
}

ContactInfo ContactPointsCircle(const RigidBody& bodyA, const RigidBody& bodyB)
{
    ContactInfo contactInfo = {};

    Vector2D centerA = bodyA.transform->position;
    Vector2D centerB = bodyB.transform->position;

    float radiusA = bodyA.radius;

    Vector2D ab = SubtractVectors(centerB, centerA);

    Vector2D direction = NormalizeVector(ab);

    Vector2D cp = AddVectors(centerA, ScaleVector(direction, radiusA));

    contactInfo.contact1 = cp;
    contactInfo.contactCount = 1;

    return contactInfo;
}

Projection ProjectVertices(const vector<Vector2D>& transformedVertices, const Vector2D& axis)
{
    Projection pr = {};

    float min = INFINITY;
    float max = -INFINITY;

    float length = hypotf(axis.x, axis.y);
    Vector2D normalizedAxis = NormalizeVector(axis);

    for (int i = 0; i < transformedVertices.size(); i++)
    {
        float projection = DotProduct(transformedVertices[i], normalizedAxis);

        if (projection < min) min = projection;
        if (projection > max) max = projection;
    }

    pr.min = min;
    pr.max = max;

    return pr;
}

Projection ProjectCircle(const Vector2D& center, float radius, const Vector2D& axis)
{
    Projection pr = {};

    float min = INFINITY;
    float max = -INFINITY;

    Vector2D direction = NormalizeVector(axis);

    Vector2D dirAndRadius = ScaleVector(direction, radius);

    Vector2D p1 = AddVectors(center, dirAndRadius);
    Vector2D p2 = SubtractVectors(center, dirAndRadius);

    min = DotProduct(p1, axis);
    max = DotProduct(p2, axis);

    if (min > max)
    {
        float temp = max;
        max = min;
        min = temp;
    }

    pr.min = min;
    pr.max = max;

    return pr;
}

int ClosestPointOnPolygon(const Vector2D& circleCenter, const vector<Vector2D>& transformedVertices)
{
    if (transformedVertices.empty())
    {
        cerr << "empty vertices" << endl;

        return -1;
    }

    int result = -1;

    float minDist = INFINITY;

    for (int i = 0; i < transformedVertices.size(); i++)
    {
        Vector2D currentVertex = transformedVertices[i];

        float dist = DistanceVector(currentVertex, circleCenter);

        if (dist < minDist)
        {
            minDist = dist;
            result = i;
        }
    }

    return result;
}

ClosestPointInfo PointSegmentDistance(const Vector2D& p, const Vector2D& a, const Vector2D& b)
{
    ClosestPointInfo cpInfo = {};

    Vector2D ab = { b.x - a.x, b.y - a.y };
    Vector2D ap = { p.x - a.x, p.y - a.y };

    float proj = DotProduct(ab, ap);

    float abLenSq = LengthSquaredVector(ab);

    float d = proj / abLenSq;

    Vector2D cp = { 0.0f,0.0f };

    if (d <= 0)
    {
        cp.x = a.x;
        cp.y = a.y;
    }
    else if (d >= 1)
    {
        cp.x = b.x;
        cp.y = b.y;
    }
    else
    {
        cp = AddVectors(a, ScaleVector(ab, d));
    }

    float distSq = DistanceSquaredVector(p, cp);

    cpInfo.distanceSq = distSq;
    cpInfo.closestPoint = cp;

    return cpInfo;
}

bool AreContactsAligned(const Vector2D& contact1, const Vector2D& contact2, const Vector2D& normal)
{
    Vector2D edge = SubtractVectors(contact2, contact1);

    float edgeLenSq = LengthSquaredVector(edge);

    if (edgeLenSq < 1e-6) return true;

    Vector2D edgeNorm = NormalizeVector(edge);

    float normalDot = abs(DotProduct(edgeNorm, normal));

    return normalDot < 0.1f;
}
