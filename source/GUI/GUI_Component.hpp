#ifndef GUI_COMPONENT_HPP
#define GUI_COMPONENT_HPP

#include "ComponentData.hpp"
#include "ComponentColors.hpp"

#include "../core/tools/appfn_consts.h"
#include "../core/tools/appfn_pathtool.hpp"
#include "../core/tools/appfn_logger.hpp"
#include "../core/math/mathUtils.hpp"
#include "../core/dataCollector/_man_Fonts.hpp"


namespace gui {
enum class ComponentState {
	CS_IDLE = 0,
	CS_HOVER,
	CS_ACTIVE,
	CS_DISABLED
};
struct ComponentTimer {
	float maxTime = 0.3f;
	float clock = 0.0f;
};
class GuiComponent: public sf::Drawable {
private:
protected:
	ComponentData mData;
	ComponentColors mColors;
	ComponentState mState;
	ComponentTimer mTimer;

	virtual void insideUpdate() = 0;
public:
	GuiComponent();
	virtual	~GuiComponent();

	// return true while that GUI element is activa and can be was updated
	virtual const bool isActived() const;

	// return true when element is disablend and cannot be updated
	virtual const bool isDisabled() const;

	// return true when cursor stay on element and pressed LMB on moment update this element
	virtual const bool isPressed() const;

	// return true when cursor say inbounds this element 
	virtual const bool isHover() const;

	// change activity this element
	// true - enable updates and can be modifyed
	virtual void changeActivity(const bool _value);

	// togle activity this element true <=> false
	// can be used if when element is disabled
	// see `isActived()`, `isDisabled()`
	virtual void togleActive();

	// return true when element is can be rendered 
	virtual const bool isVisable() const;

	// togle activity this element true <=> false
	// can be used if when element is disabled
	// see `isActived()`, `isDisabled()`
	virtual void togleVisability();

	// behavior
	virtual const ComponentState& getState() const { return mState; }

	// return position of element (float)
	virtual const sf::Vector2f getPosition() const;
	// return size of element (float)
	virtual const sf::Vector2f getSize() const;
	// return rectangle of element (float, float)
	virtual const sf::FloatRect getBounds() const;

	// update inside clock
	void updateKeyTime(const float& delta_time);

	// return true when indise clock count hold time
	// else return false
	const bool getKeytime();



	virtual void setPosition(const sf::Vector2f _pos);
	virtual void setSize(const sf::Vector2f _size);
	virtual void setRectangleBounds(const sf::FloatRect _rect);
	virtual void updateColor();

	virtual void update(const float& delta_time, const sf::Vector2f& mousePosWindow) = 0;
	virtual	void draw(sf::RenderTarget& target, sf::RenderStates states) const = 0;
};
} // namespace gui
#endif /* GUI_COMPONENT */