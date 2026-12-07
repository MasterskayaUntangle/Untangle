#pragma once
#include "../../client/session/game_session.h" //IGameSession
#include <optional>
#include <cstdint>

namespace client::app_ui {
	/**
	 * @brief Контроллер обработки действий мыши с игровыми узлами.
	 *
	 * Инкапсулирует логику Drag-and-Drop и отслеживает
	 * активный и наведённый узлы независимо от событий SFML.
	 */
	class InputController {
	public:
		/**
		 * @brief Обрабатывает перемещение мыши.
		 * @param world_pos Позиция курсора.
		 * @param session Игровая сессия для взаимодействия с игровыми узлами.
		 */
		void handleMouseMove(common::math::Point2D world_pos, client::session::IGameSession& session);
		
		
		/**
		 * @brief Обрабатывает нажатие кнопки мыши.
		 * @param world_pos Позиция курсора.
		 * @param session Игровая сессия для взаимодействия с игровыми узлами.
		 */
		void handleMousePress(common::math::Point2D world_pos, client::session::IGameSession& session);
		
		
		/**
		 * @brief Обрабатывает отпускание кнопки мыши.
		 * @param session Игровая сессия для взаимодействия с игровыми узлами.
		 */
		void handleMouseRelease(client::session::IGameSession& session);
		
		
		/**
		 * @brief Возвращает идентификатор узла, на который наведён курсор.
		 * @return Идентификатор наведённого узла или std::nullopt,
		 *         если курсор не находится над каким-либо узлом.
		 */
		std::optional<std::uint32_t> getHoveredNode();
	
	private:
		///Идентификатор узла, с которым сейчас выполняется действие.
		std::optional<std::uint32_t> active_node_id_;
		
		///Идентификатор узла, над которым находится курсор мыши.
		std::optional<std::uint32_t> hovered_node_id_;
	};
}//namespace client::app_ui
