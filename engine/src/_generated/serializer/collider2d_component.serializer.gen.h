#pragma once

#include "runtime\function\world\components\collider2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const BoxCollider2DComponent& instance);

template<>
BoxCollider2DComponent& Serializer::read(const Json& json_context, BoxCollider2DComponent& instance);
template<>
Json Serializer::write(const CircleCollider2DComponent& instance);

template<>
CircleCollider2DComponent& Serializer::read(const Json& json_context, CircleCollider2DComponent& instance);
template<>
Json Serializer::write(const CapsuleCollider2DComponent& instance);

template<>
CapsuleCollider2DComponent& Serializer::read(const Json& json_context, CapsuleCollider2DComponent& instance);
template<>
Json Serializer::write(const EdgeCollider2DComponent& instance);

template<>
EdgeCollider2DComponent& Serializer::read(const Json& json_context, EdgeCollider2DComponent& instance);
template<>
Json Serializer::write(const PolygonCollider2DComponent& instance);

template<>
PolygonCollider2DComponent& Serializer::read(const Json& json_context, PolygonCollider2DComponent& instance);

} // namespace dodoe


