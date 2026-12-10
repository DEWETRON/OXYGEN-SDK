// Copyright DEWETRON GmbH 2014

#pragma once

#include "odkapi_node_list_xml.h"
#include "odkapi_property_xml.h"

#include <string_view>
#include <vector>

namespace odk
{
    /**
     * @brief The PropertyList class has a list of Properties than can be converted
     * from/to XML
     *
     * \sa Properties
     */
    class PropertyList : public NodeList<Property>
    {
    public:
        PropertyList();
        PropertyList(std::initializer_list<Property> props);
        explicit PropertyList(const std::vector<Property>& props);

        Property& getProperty(size_t idx);
        const Property& getProperty(size_t idx) const;
        Property getPropertyByName(std::string_view name) const;
        PropertyList& setProperty(const Property& p);
        bool containsProperty(std::string_view name) const;

        void setBool(std::string_view name, bool value);
        bool getBool(std::string_view name) const;
        bool getBool(std::size_t idx) const;

        void setSigned(std::string_view name, std::int32_t value);
        void setSigned(std::string_view name, std::int64_t value);
        std::int64_t getSigned(std::string_view name) const;
        std::int64_t getSigned(std::size_t idx) const;

        void setUnsigned(std::string_view name, std::uint64_t value);
        std::uint64_t getUnsigned(std::string_view name) const;
        std::uint64_t getUnsigned(std::size_t idx) const;

        void setDouble(std::string_view name, double value);
        double getDouble(std::string_view name) const;
        double getDouble(std::size_t idx) const;

        void setString(std::string_view name, std::string_view value);
        std::string getString(std::string_view name) const;
        std::string getString(std::size_t idx) const;

        void setXmlString(std::string_view name, std::string_view value);
        std::string getXmlString(std::string_view name) const;
        std::string getXmlString(std::size_t idx) const;

        void setScalar(std::string_view name, double value, std::string_view unit);
        odk::Scalar getScalar(std::string_view name) const;
        odk::Scalar getScalar(std::size_t idx) const;

        void setChannelId(std::string_view name, ChannelID id);
        ChannelID getChannelId(std::string_view name) const;
        ChannelID getChannelId(std::size_t idx) const;

        void setPropertyList(std::string_view name, const PropertyList& props);
        PropertyList getPropertyList(std::string_view name) const;
        PropertyList getPropertyList(std::size_t idx) const;

        bool operator==(const PropertyList& other) const;
    };
} // namespace neoncfg
