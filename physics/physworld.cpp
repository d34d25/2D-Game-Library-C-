#include "physworld.h"

bool PhysWorld::ShouldSkipFriction(const Vector2D& normal, bool directionalFriction, float angleTolerance, const RigidBody& bodyA, const RigidBody& bodyB)
{
    if (!directionalFriction) return false;

    if (bodyA.IsCircle() || bodyB.IsCircle()) return false;

    if (gravity.x != 0.0f || gravity.y != 0.0f)
    {
        Vector2D gravityNorm = NormalizeVector(gravity);

        if (!bodyA.isStatic && !bodyB.isStatic)
        {
            float alignment = DotProduct(normal, gravityNorm);

            bool isSideContact = abs(alignment) < angleTolerance;

            return isSideContact;
        }
        else
        {
            const RigidBody* dynamicBody = bodyA.isStatic ? &bodyB : &bodyA;
            const RigidBody* staticBody = bodyA.isStatic ? &bodyA : &bodyB;

            Vector2D toDynamic = SubtractVectors(staticBody->transform->position,
                dynamicBody->transform->position);

            Vector2D normalB = normal;

            if (DotProduct(normalB, toDynamic) < 0.0f)
            {
                normalB.x = -normalB.x;
                normalB.y = -normalB.y;
            }

            float dot = DotProduct(normalB, gravityNorm);

            return dot < angleTolerance;
        }
    }

    return false;
}

void PhysWorld::InitPhysWorld(vector<RigidBody*> bodies, const Vector2D& gravity, PhysWorldParams params)
{
    this->bodies = bodies;
    this->gravity = gravity;
    this->params = params;
}

void PhysWorld::AddBody(RigidBody* body)
{
    bodies.push_back(body);
}

void PhysWorld::PopBody()
{
    bodies.pop_back();
}

void PhysWorld::Step()
{
    int n = bodies.size();

    for (int iteration = 0; iteration < params.iterations; iteration++)
    {
        for (int i = 0; i < n; i++)
        {
            RigidBody* currentBody = bodies[i];

            currentBody->UpdateBody(params.dt, gravity, params.iterations);
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                RigidBody* bodyA = bodies[i];
                RigidBody* bodyB = bodies[j];

                if (bodyA->isStatic && bodyB->isStatic) continue;

                if (!bodyA->hasCollisions || !bodyA->hasCollisions) continue;

                if (!AABBvsAABB(bodyA->aabb, bodyB->aabb)) continue;

                CollisionStep(bodyA, bodyB);
            }
        }
        
    }
}

void PhysWorld::CollisionStep(RigidBody* bodyA, RigidBody* bodyB)
{
    CollisionResult result = ResolveCollisions(bodyA, bodyB);

    if (result.collision)
    {
        SeparateBodies(bodyA, bodyB, result);

        ContactInfo contacts = FindContactPoints(*bodyA, *bodyB);

        Mainfold mainfold;

        mainfold.bodyA = bodyA;
        mainfold.bodyB = bodyB;

        mainfold.normal = result.normal;
        mainfold.depth = result.depth;

        mainfold.contact1 = contacts.contact1;
        mainfold.contact2 = contacts.contact2;
        mainfold.contactCount = contacts.contactCount;

        ResolveCollisionsWithRotationsAndFriction(mainfold);
    }
}

void PhysWorld::SeparateBodies(RigidBody* bodyA, RigidBody* bodyB, CollisionResult& result)
{
    if (bodyA->HasInfiniteMass() || bodyA->isStatic)
    {
        bodyB->Move({ result.normal.x * result.depth, result.normal.y * result.depth });
    }
    else if (bodyB->HasInfiniteMass() || bodyB->isStatic)
    {
        bodyA->Move({ -result.normal.x * result.depth, -result.normal.y * result.depth });
    }
    else
    {
        bodyA->Move({ -result.normal.x * result.depth, -result.normal.y * result.depth });
        bodyB->Move({ result.normal.x * result.depth, result.normal.y * result.depth });
    }
}

CollisionResult PhysWorld::ResolveCollisions(RigidBody* bodyA, RigidBody* bodyB)
{
    CollisionResult result = {};

    if (!bodyA->IsCircle() && !bodyB->IsCircle())
    {
        result = SAT(*bodyA, *bodyB);
    }
    else if (!bodyA->IsCircle() && bodyB->IsCircle())
    {
        result = CircleVsPolygon(*bodyB, *bodyA);
    }
    else if (bodyA->IsCircle() && !bodyB->IsCircle())
    {
        result = CircleVsPolygon(*bodyA, *bodyB);

        if (result.collision)
        {
            result.normal.x = -result.normal.x;
            result.normal.y = -result.normal.y;
        }
    }
    else if (bodyA->IsCircle() && bodyB->IsCircle())
    {
        result = CircleVsCircle(*bodyA, *bodyB);
    }

    return result;
}


void PhysWorld::ResolveCollisionsWithRotationsAndFriction(const Mainfold& mainfold)
{
    RigidBody* bodyA = mainfold.bodyA;
    RigidBody* bodyB = mainfold.bodyB;

    const Vector2D normal = mainfold.normal;

    const Vector2D contact1 = mainfold.contact1;
    const Vector2D contact2 = mainfold.contact2;
    const int contactCount = mainfold.contactCount;

    float sf = 0.0f;
    float df = 0.0f;

    if (bodyA->staticFriction == 0.0f || bodyB->staticFriction == 0.0f)
    {
        sf = 0.0f;
    }
    else
    {
        sf = (bodyA->staticFriction + bodyB->staticFriction) * 0.5f;
    }

    if (bodyA->dynamicFriction == 0.0f || bodyB->dynamicFriction == 0.0f)
    {
        df = 0.0f;
    }
    else
    {
        df = (bodyA->dynamicFriction + bodyB->dynamicFriction) * 0.5f;
    }

    float e = 0.0f;

    if (bodyA->HasInfiniteMass() || bodyA->isStatic)
    {
        e = bodyB->restitution;
    }
    else if (bodyB->HasInfiniteMass() || bodyB->isStatic)
    {
        e = bodyA->restitution;
    }
    else
    {
        e = m_min(bodyA->restitution, bodyB->restitution);
    }

    Vector2D contactList[2] = { contact1, contact2 };

    jList.resize(contactCount);
    frictionImpulseList.resize(contactCount);
    impulseList.resize(contactCount);
    raList.resize(contactCount);
    rbList.resize(contactCount);

    for (int i = 0; i < contactCount; i++)
    {
        jList[i] = 0.0f;
        frictionImpulseList[i] = { 0.0f,0.0f };
        impulseList[i] = { 0.0f,0.0f };
        raList[i] = { 0.0f,0.0f };
        rbList[i] = { 0.0f,0.0f };
    }

    for (int i = 0; i < contactCount; i++)
    {
        Vector2D ra = { 0.0f,0.0f };

        Vector2D rb = { 0.0f,0.0f };

        ra = SubtractVectors(contactList[i], bodyA->transform->position);
        rb = SubtractVectors(contactList[i], bodyB->transform->position);

        raList[i] = ra;
        rbList[i] = rb;

        Vector2D raPerp = { -ra.y,ra.x };
        Vector2D rbPerp = { -rb.y,rb.x };

        Vector2D angularLinearVelA = ScaleVector(raPerp, bodyA->angularVelocity);
        Vector2D angularLinearVelB = ScaleVector(rbPerp, bodyB->angularVelocity);

        Vector2D relativeVel = SubtractVectors(
            AddVectors(bodyB->linearVelocity, angularLinearVelB),
            AddVectors(bodyA->linearVelocity, angularLinearVelA)
        );

        float contactVelocityMag = DotProduct(relativeVel, normal);

        if (contactVelocityMag > 0.0f) continue;

        float raPerpDotN = DotProduct(raPerp, normal);
        float rbPerpDotN = DotProduct(rbPerp, normal);

        float denominator = bodyA->GetInverseMass() + bodyB->GetInverseMass() +
            (raPerpDotN * raPerpDotN) * bodyA->GetInverseInertia() +
            (rbPerpDotN * rbPerpDotN) * bodyB->GetInverseInertia();


        float j;

        if (contactCount == 2 && AreContactsAligned(contact1, contact2, normal))
        {
            relativeVel = SubtractVectors(bodyB->linearVelocity, bodyA->linearVelocity);

            j = -(1 + e) * DotProduct(relativeVel, normal);

            j /= bodyA->GetInverseMass() + bodyB->GetInverseMass();

            j /= contactCount;
        }
        else
        {
            j = -(1 + e) * contactVelocityMag;

            j /= denominator;

            j /= contactCount;
        }

        jList[i] = j;

        Vector2D impulse = { 0.0f,0.0f };

        impulse.x = j * normal.x;
        impulse.y = j * normal.y;

        impulseList[i] = impulse;
    }

    for (int i = 0; i < contactCount; i++)
    {
        Vector2D& impulse = impulseList[i];

        Vector2D& ra = raList[i];
        Vector2D& rb = rbList[i];

        if (!bodyA->isStatic)
        {
            bodyA->linearVelocity.x += -impulse.x * bodyA->GetInverseMass();
            bodyA->linearVelocity.y += -impulse.y * bodyA->GetInverseMass();
        }

        if (!bodyA->noRotation)
        {
            bodyA->angularVelocity += -CrossProduct(ra, impulse) * bodyA->GetInverseInertia();
        }

        if (!bodyB->isStatic)
        {
            bodyB->linearVelocity.x += impulse.x * bodyB->GetInverseMass();
            bodyB->linearVelocity.y += impulse.y * bodyB->GetInverseMass();
        }

        if (!bodyB->noRotation)
        {
            bodyB->angularVelocity += CrossProduct(rb, impulse) * bodyB->GetInverseInertia();
        }
    }

    //friction
    for (int i = 0; i < contactCount; i++)
    {
        Vector2D ra = { 0.0f,0.0f };

        Vector2D rb = { 0.0f,0.0f };

        ra = SubtractVectors(contactList[i], bodyA->transform->position);
        rb = SubtractVectors(contactList[i], bodyB->transform->position);

        raList[i] = ra;
        rbList[i] = rb;

        Vector2D raPerp = { -ra.y,ra.x };
        Vector2D rbPerp = { -rb.y,rb.x };

        Vector2D angularLinearVelA = ScaleVector(raPerp, bodyA->angularVelocity);
        Vector2D angularLinearVelB = ScaleVector(rbPerp, bodyB->angularVelocity);

        Vector2D relativeVel = SubtractVectors(
            AddVectors(bodyB->linearVelocity, angularLinearVelB),
            AddVectors(bodyA->linearVelocity, angularLinearVelA)
        );

        float dot = DotProduct(relativeVel, normal);

        Vector2D tangent = SubtractVectors(relativeVel, ScaleVector(normal, dot));

        if (AlmostEqualVector(tangent, { 0.0f,0.0f })) continue;

        tangent = NormalizeVector(tangent);

        float raPerpDotT = DotProduct(raPerp, tangent);
        float rbPerpDotT = DotProduct(rbPerp, tangent);

        float denominator = bodyA->GetInverseMass() + bodyB->GetInverseMass() +
            (raPerpDotT * raPerpDotT) * bodyA->GetInverseInertia() +
            (rbPerpDotT * rbPerpDotT) * bodyB->GetInverseInertia();


        float j = jList[i];

        float jt = 0.0f;

        jt = -DotProduct(relativeVel, tangent);

        jt /= denominator;

        jt /= contactCount;

        Vector2D frictionImpulse = { 0.0f,0.0f };

        if (abs(jt) <= j * sf)
        {
            frictionImpulse.x = jt * tangent.x;
            frictionImpulse.y = jt * tangent.y;
        }
        else
        {
            frictionImpulse.x = -j * tangent.x * df;
            frictionImpulse.y = -j * tangent.y * df;
        }

        frictionImpulseList[i] = frictionImpulse;
    }

    for (int i = 0; i < contactCount; i++)
    {
        Vector2D frictionImpulse = frictionImpulseList[i];

        Vector2D ra = raList[i];
        Vector2D rb = rbList[i];

        if (ShouldSkipFriction(normal, params.directionalFriction,
            params.angleTolerance, *bodyA, *bodyB))
        {
            continue;
        }

        if (!bodyA->isStatic)
        {
            bodyA->linearVelocity.x += -frictionImpulse.x * bodyA->GetInverseMass();
            bodyA->linearVelocity.y += -frictionImpulse.y * bodyA->GetInverseMass();
        }

        if (!bodyA->noRotation)
        {
            bodyA->angularVelocity += -CrossProduct(ra, frictionImpulse) * bodyA->GetInverseInertia();
        }

        if (!bodyB->isStatic)
        {
            bodyB->linearVelocity.x += frictionImpulse.x * bodyB->GetInverseMass();
            bodyB->linearVelocity.y += frictionImpulse.y * bodyB->GetInverseMass();
        }

        if (!bodyB->noRotation)
        {
            bodyB->angularVelocity += CrossProduct(rb, frictionImpulse) * bodyB->GetInverseInertia();
        }
    }

    ContactInfo contacts;

    contacts.contact1 = mainfold.contact1;
    contacts.contact2 = mainfold.contact2;
    contacts.contactCount = mainfold.contactCount;
}
