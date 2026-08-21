////////////////////////////////////////////////////////////////
//
// DashedCircleShape is SFML like object based on SircleShape
//
////////////////////////////////////////////////////////////////

#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

class DashedCircleShape: public sf::Drawable, public sf::Transformable {
public:
	////////////////////////////////////////////////////////////
	/// \brief Default constructor
	///
	/// \param radius     Radius of the circle
	/// \param pointCount Number of points composing the circle
	///
	////////////////////////////////////////////////////////////
	explicit DashedCircleShape(float radius = 0, std::size_t pointCount = 30);

	////////////////////////////////////////////////////////////
	/// \brief Set the radius of the circle
	///
	/// \param radius New radius of the circle
	///
	/// \see `getRadius`
	///
	////////////////////////////////////////////////////////////
	void setRadius(float radius);

	////////////////////////////////////////////////////////////
	/// \brief Get the radius of the circle
	///
	/// \return Radius of the circle
	///
	/// \see `setRadius`
	///
	////////////////////////////////////////////////////////////
	[[nodiscard]] float getRadius() const;

	////////////////////////////////////////////////////////////
	/// \brief Set the number of points of the circle
	///
	/// \param count New number of points of the circle
	///
	/// \see `getPointCount`
	///
	////////////////////////////////////////////////////////////
	void setPointCount(std::size_t count);

	////////////////////////////////////////////////////////////
	/// \brief Get the number of points of the circle
	///
	/// \return Number of points of the circle
	///
	/// \see `setPointCount`
	///
	////////////////////////////////////////////////////////////
	[[nodiscard]] std::size_t getPointCount() const;

	////////////////////////////////////////////////////////////
	/// \brief Get a point of the circle
	///
	/// The returned point is in local coordinates, that is,
	/// the shape's transforms (position, rotation, scale) are
	/// not taken into account.
	/// The result is undefined if `index` is out of the valid range.
	///
	/// \param index Index of the point to get, in range [0 .. getPointCount() - 1]
	///
	/// \return `index`-th point of the shape
	///
	////////////////////////////////////////////////////////////
	[[nodiscard]] sf::Vector2f getPoint(std::size_t index) const;

	////////////////////////////////////////////////////////////
	/// \brief Get the geometric center of the circle
	///
	/// The returned point is in local coordinates, that is,
	/// the shape's transforms (position, rotation, scale) are
	/// not taken into account.
	///
	/// \return The geometric center of the shape
	///
	////////////////////////////////////////////////////////////
	[[nodiscard]] sf::Vector2f getGeometricCenter() const;


	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
	void update();
	////////////////////////////////////////////////////////////
	// Member data
	////////////////////////////////////////////////////////////
	float       m_radius;     //!< Radius of the circle
	std::size_t m_pointCount; //!< Number of points composing the circle

	sf::VertexArray    m_vertices{sf::PrimitiveType::Lines};
	sf::FloatRect      m_insideBounds;

};
