//
// Created by GreenMuffin on 2026/3/12.
//

#ifndef DODOE_ENTITY_H
#define DODOE_ENTITY_H

#include "dopch.h"

#include "registry.h"
#include "components/id_component.h"

#include "entt/entt.hpp"

namespace dodoe {
	class Entity;
	class Scene;
	class Registry;
	entt::entity GetEntityHandle_Help(const Entity& entity);
	Entity CreateEntityByScene_Help(Scene* scene, entt::entity handle);
	Registry& GetSceneRegitry_Help(Scene* scene);
	template<typename T>
	void OnComponentAdd_Help(Scene* scene, Entity entity, T& component);

	class Entity {
		friend class Registry;
		friend class Scene;
		friend entt::entity GetEntityHandle_Help(const Entity& entity);
		friend Entity CreateEntityByScene_Help(Scene* scene, entt::entity handle);
	public:
		Entity() = default;
		Entity(entt::entity entity) : handle_(entity) {}
		Entity(Scene* scene, entt::entity entity) : scene_(scene), handle_(entity) {}

		template<typename T, typename...Args>
		T& addComponent(Args&&... args) {
			DO_ASSERT(!hasComponent<T>(), "Entity already has the component!");
			if constexpr (std::is_empty_v<T>) {
				GetSceneRegitry_Help(scene_).emplace<T>(*this, std::forward<Args>(args)...);
				return EmptyComponentInstance<T>();
			} else {
				T& component = GetSceneRegitry_Help(scene_).emplace<T>(*this, std::forward<Args>(args)...);
				OnComponentAdd_Help(scene_, *this, component);
				return component;
			}
		}

		template<typename T, typename...Args>
		T& addOrReplaceComponent(Args&&... args) {
			if constexpr (std::is_empty_v<T>) {
				GetSceneRegitry_Help(scene_).emplace_or_replace<T>(*this, std::forward<Args>(args)...);
				return EmptyComponentInstance<T>();
			} else {
				T& component = GetSceneRegitry_Help(scene_).emplace_or_replace<T>(*this, std::forward<Args>(args)...);
				OnComponentAdd_Help(scene_, *this, component);
				return component;
			}
		}

		template<typename T>
		T& getComponent() {
			DO_ASSERT(hasComponent<T>(), "Entity does not have the component!");
			if constexpr (std::is_empty_v<T>) {
				return EmptyComponentInstance<T>();
			} else {
				return GetSceneRegitry_Help(scene_).get<T>(*this);
			}
		}

		template<typename T>
		const T& getComponent() const {
			DO_ASSERT(hasComponent<T>(), "Entity does not have the component!");
			if constexpr (std::is_empty_v<T>) {
				return EmptyComponentInstance<T>();
			} else {
				return GetSceneRegitry_Help(scene_).get<T>(*this);
			}
		}

		template<typename T>
		bool hasComponent() const {
			return GetSceneRegitry_Help(scene_).all_of<T>(*this);
		}

		template<typename T>
		void removeComponent() {
			DO_ASSERT(hasComponent<T>(), "Entity does not have the component!");
			GetSceneRegitry_Help(scene_).remove<T>(*this);
		}

		[[nodiscard]] static entt::entity NullEntity() { return entt::null; }
		[[nodiscard]] entt::entity handle() const { return handle_; }
		[[nodiscard]] bool valid() const { return handle_ != entt::null; }
		[[nodiscard]] Scene* getScene() const { return scene_; }

		[[nodiscard]] UUID uuid() { return getComponent<IDComponent>().id; }
		[[nodiscard]] const String& name() { return getComponent<IDComponent>().name; }

		void setActive(bool active);
		[[nodiscard]] bool activeSelf() const;
		[[nodiscard]] DODOE_API bool activeInHierarchy() const;
		[[nodiscard]] static bool activeInHierarchy(entt::registry& registry, entt::entity entity);
		
		explicit operator bool() const { return valid(); }
		bool operator==(const Entity&) const = default;
		operator ui32() const { return static_cast<ui32>(handle_); }

	private:
		template<typename T>
		static T& EmptyComponentInstance() {
			static T instance{};
			return instance;
		}

		[[nodiscard]] static Entity from_handle(const entt::entity handle) {
			Entity entity;
			entity.handle_ = handle;
			return entity;
		}

		entt::entity handle_{ entt::null };
		Scene* scene_{ nullptr };
	};

} // dodoe

#endif // !DODOE_ENTITY_H
