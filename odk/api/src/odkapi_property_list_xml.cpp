// Copyright DEWETRON GmbH 2014

#include "odkapi_property_list_xml.h"

#include <algorithm>

namespace odk
{

    PropertyList::PropertyList()
    {
    }

    PropertyList::PropertyList(std::initializer_list<Property> props)
    {
        for (const auto& p : props)
        {
            setProperty(p);
        }
    }

    PropertyList::PropertyList(const std::vector<Property>& props)
    {
        for (const auto& p : props)
        {
            setProperty(p);
        }
    }

    Property& PropertyList::getProperty(size_t idx)
    {
        return getNode(idx);
    }

    const Property& PropertyList::getProperty(size_t idx) const
    {
        return getNode(idx);
    }

    Property PropertyList::getPropertyByName(std::string_view name) const
    {
        const auto match =
                std::find_if(
                    cbegin(), cend(),
                    [name] (const odk::Property& property)
                    {
                        return property.getName() == name;
                    });
        return match != cend() ? *match : Property { };
    }

    bool PropertyList::containsProperty(std::string_view name) const
    {
        const auto match =
                std::find_if(
                    cbegin(), cend(),
                    [name] (const odk::Property& property)
                    {
                        return property.getName() == name;
                    });
        return match != cend();
    }

    PropertyList& PropertyList::setProperty(const Property& p)
    {
        if (!p.getName().empty())
        {
            const auto match =
                std::find_if(
                    begin(), end(),
                    [&p](const odk::Property& property)
                    {
                        return property.getName() == p.getName();
                    });
            if (match != end())
            {
                erase(match, match + 1);
            }
        }
        append(p);
        return *this;
    }

    bool PropertyList::operator==(const PropertyList& other) const
    {
        return NodeList<Property>::operator==(other);
    }

    void PropertyList::setBool(std::string_view name, bool value)
    {
        Property prop(name);
        prop.setValue(value);
        setProperty(prop);
    }
    bool PropertyList::getBool(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::BOOLEAN)
        {
            return prop.getBoolValue();
        }
        return false;
    }
    bool PropertyList::getBool(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::BOOLEAN)
        {
            return prop.getBoolValue();
        }
        return std::numeric_limits<double>::signaling_NaN();
    }

    void PropertyList::setSigned(std::string_view name, std::int32_t value)
    {
        Property prop(name);
        prop.setValue(value);
        setProperty(prop);
    }

    void PropertyList::setSigned(std::string_view name, std::int64_t value)
    {
        Property prop(name);
        prop.setValue(value);
        setProperty(prop);
    }
    std::int64_t PropertyList::getSigned(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::INTEGER || prop.getType() == odk::Property::INTEGER64)
        {
            return prop.getInt64Value();
        }
        return 0;
    }
    std::int64_t PropertyList::getSigned(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::INTEGER || prop.getType() == odk::Property::INTEGER64)
        {
            return prop.getInt64Value();
        }
        return 0;
    }

    void PropertyList::setUnsigned(std::string_view name, std::uint64_t value)
    {
        Property prop(name);
        prop.setValue(value);
        setProperty(prop);
    }
    std::uint64_t PropertyList::getUnsigned(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::UNSIGNED_INTEGER || prop.getType() == odk::Property::UNSIGNED_INTEGER64)
        {
            return prop.getUnsignedInt64Value();
        }
        return 0;
    }
    std::uint64_t PropertyList::getUnsigned(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::UNSIGNED_INTEGER || prop.getType() == odk::Property::UNSIGNED_INTEGER64)
        {
            return prop.getUnsignedInt64Value();
        }
        return 0;
    }

    void PropertyList::setDouble(std::string_view name, double value)
    {
        Property prop(name);
        prop.setValue(value);
        setProperty(prop);
    }
    double PropertyList::getDouble(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::FLOATING_POINT_NUMBER)
        {
            return prop.getDoubleValue();
        }
        return std::numeric_limits<double>::signaling_NaN();
    }
    double PropertyList::getDouble(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::FLOATING_POINT_NUMBER)
        {
            return prop.getDoubleValue();
        }
        return std::numeric_limits<double>::signaling_NaN();
    }

    void PropertyList::setString(std::string_view name, std::string_view value)
    {
        Property prop(name);
        prop.setValue(value);
        setProperty(prop);
    }
    std::string PropertyList::getString(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::STRING)
        {
            return prop.getStringValue();
        }
        return {};
    }
    std::string PropertyList::getString(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::STRING)
        {
            return prop.getStringValue();
        }
        return {};
    }

    void PropertyList::setXmlString(std::string_view name, std::string_view value)
    {
        Property prop(name);
        prop.setValue(value, Property::StringFormat::STRING_XML);
        setProperty(prop);
    }
    std::string PropertyList::getXmlString(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::STRING)
        {
            return prop.getStringValue();
        }
        return {};
    }
    std::string PropertyList::getXmlString(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::STRING)
        {
            return prop.getStringValue();
        }
        return {};
    }

    void PropertyList::setScalar(std::string_view name, double value, std::string_view unit)
    {
        Property prop(name);
        prop.setValue(Scalar(value, unit));
        setProperty(prop);
    }
    odk::Scalar PropertyList::getScalar(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::SCALAR)
        {
            return prop.getScalarValue();
        }
        return {};
    }
    odk::Scalar PropertyList::getScalar(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::SCALAR)
        {
            return prop.getScalarValue();
        }
        return {};
    }

    void PropertyList::setChannelId(std::string_view name, ChannelID id)
    {
        Property prop(name);
        prop.setChannelIDValue(id);
        setProperty(prop);
    }
    ChannelID PropertyList::getChannelId(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::CHANNEL_ID)
        {
            return prop.getChannelIDValue();
        }
        return {};
    }
    ChannelID PropertyList::getChannelId(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::CHANNEL_ID)
        {
            return prop.getChannelIDValue();
        }
        return {};
    }

    void PropertyList::setPropertyList(std::string_view name, const PropertyList& props)
    {
        Property prop(name);
        prop.setValue(props);
        setProperty(prop);
    }
    PropertyList PropertyList::getPropertyList(std::string_view name) const
    {
        auto prop = getPropertyByName(name);
        if (prop.getType() == odk::Property::PROPERTY_LIST)
        {
            return prop.getPropertyListValue();
        }
        return {};
    }
    PropertyList PropertyList::getPropertyList(std::size_t idx) const
    {
        auto prop = getProperty(idx);
        if (prop.getType() == odk::Property::PROPERTY_LIST)
        {
            return prop.getPropertyListValue();
        }
        return {};
    }

} // namespace neoncfg
