// Copyright DEWETRON GmbH 2019
#pragma once

#include "odkfw_interfaces.h"

#include <filesystem>
#include <regex>
#include <limits>
#include <string_view>
#include <version>

#ifdef __cpp_lib_span
#include <span>
#endif

namespace odk
{
namespace framework
{
    class PropertyBase : public IfChannelProperty
    {
    public:
        // if false, the property is hidden from oxygen (not save in setups or accessible in any way)
        void setLive(bool live)
        {
            m_live = live;
            notifyChanged();
        }

        ODK_NODISCARD bool isLive() const noexcept
        {
            return m_live;
        }

        // indicates if the items should be shown automatically in oxygen (channel list etc.)
        void setVisiblity(std::string_view v)
        {
            m_visibility = v;
            notifyChanged();
        }

        ODK_NODISCARD std::string getVisiblity() const
        {
            return m_visibility;
        }

        void setItemHint(std::string_view hint)
        {
            m_item_hint = hint;
            notifyChanged();
        }

        ODK_NODISCARD std::string getItemHint() const
        {
            return m_item_hint;
        }

        void addToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override
        {
            if(isLive())
            {
                doAddToTelegram(telegram, property_name);
                addBaseConstraints(telegram, property_name);
            }
        }

        /**
         * Starts updating the internal state and suppresses notify changed calls until endUpdate()
         */
        void beginUpdate();
        /**
         * emits notifyChanged() if anything notify-worthy has happend since the last beginUpdate() call
         */
        void endUpdate();

    protected:
        PropertyBase() noexcept
            : m_live(true)
            , m_notify_state(0)
            , m_change_listener(nullptr)
        {
        }

        void setChangeListener(IfChannelPropertyChangeListener* l) override;

        void notifyChanged();

        void addBaseConstraints(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const;

        virtual void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const = 0;

    private:
        bool m_live;
        uint8_t m_notify_state;
        std::string m_visibility;
        std::string m_item_hint;
        IfChannelPropertyChangeListener* m_change_listener;
    };

    // This property is not intended to be used directly
    // The ODK-Framework will use this property on Load-Setup, das detailed information
    // about the actual type is plugin-knowledge
    class RawPropertyHolder : public PropertyBase
    {
    public:
        RawPropertyHolder();
        explicit RawPropertyHolder(const odk::Property& value);

        bool update(const odk::Property& value) override;

        inline const odk::Property& getProperty() const
        {
            return m_value;
        }

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::Property m_value;
    };

    class EditableUnsignedProperty : public PropertyBase
    {
    public:
        EditableUnsignedProperty(const RawPropertyHolder& value);
        explicit EditableUnsignedProperty(unsigned int val, unsigned int mi = 1, unsigned int ma = 0) noexcept;

        ODK_NODISCARD unsigned int getValue() const noexcept;

        void setValue(unsigned int v);

        void setMinMaxConstraint(unsigned int min = 1, unsigned int max = 0);

        bool update(const odk::Property& value) override;

        ODK_NODISCARD bool hasValidRange() const noexcept;

        void addOption(unsigned int val);

        void addOptions(const unsigned int* values, std::size_t num);

#ifdef __cpp_lib_span
        /**
         * appends the given values as additional options, same as addOptions(values.data(), values.size())
         */
        void addOptions(std::span<const unsigned int> values)
        {
            addOptions(values.data(), values.size());
        }
#endif

        void clearOptions();

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        unsigned int m_value;
        unsigned int m_min;
        unsigned int m_max;
        std::vector<unsigned int> m_options;
    };

    class EditableFloatingPointProperty : public PropertyBase
    {
    public:
        EditableFloatingPointProperty(const RawPropertyHolder& value);
        explicit EditableFloatingPointProperty(double value, double mi = 1., double ma = 0.) noexcept;

        ODK_NODISCARD double getValue() const noexcept;

        void setValue(double value);

        void setMinMaxConstraint(double min = 1.0, double max = 0.0);

        bool update(const odk::Property& value) override;

        ODK_NODISCARD bool hasValidRange() const noexcept;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        double m_value;
        double m_min;
        double m_max;
    };

    class EditableScalarProperty : public PropertyBase
    {
    public:
        EditableScalarProperty(const RawPropertyHolder& value);
        EditableScalarProperty(double val, std::string_view unit, double mi = 1.0, double ma = 0.0);
        EditableScalarProperty(odk::Scalar scalar, double mi = 1.0, double ma = 0.0);

        ODK_NODISCARD odk::Scalar getValue() const;
        void setValue(const odk::Scalar& s);
        void setValue(double value, std::string_view unit);

        void setMinMaxConstraint(double min = 1, double max = 0);

        bool update(const odk::Property& value) override;

        ODK_NODISCARD bool hasValidRange() const;

        void addOption(double val);

        void addOptions(const double* values, std::size_t num);

#ifdef __cpp_lib_span
        /**
         * appends the given values as additional options, same as addOptions(values.data(), values.size())
         */
        void addOptions(std::span<const double> values)
        {
            addOptions(values.data(), values.size());
        }
#endif

        void clearOptions();

        /**
         * Replaces all options with the given values and notifies the host if they changed
         *  Unlike clearOptions()/addOptions(), this also sends a changed list when the value itself
         *  stays the same (e.g. when the list is rebuilt in update()).
         */
        void setOptions(const double* values, std::size_t num);

#ifdef __cpp_lib_span
        /**
         * same as setOptions(values.data(), values.size())
         */
        void setOptions(std::span<const double> values)
        {
            setOptions(values.data(), values.size());
        }
#endif

        /**
         * Adds a string alias (e.g. "Auto") for the given value
         *  The host can select the alias instead of entering a number; whenever the property holds
         *  exactly this value, it is reported to the host as the alias text instead of the scalar.
         */
        void addStringOption(std::string_view text, double value = 0);

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        double m_value;
        std::string m_unit;
        double m_min;
        double m_max;
        std::vector<double> m_options;
        std::vector<std::pair<std::string, double>> m_string_options;
    };

    class EditableFilePathProperty : public PropertyBase
    {
    public:
        enum class FileType : uint8_t
        {
            INPUT_FILE,
            OUTPUT_FILE,
            DIRECTORY
        };

        explicit EditableFilePathProperty(const RawPropertyHolder& value);
        EditableFilePathProperty(FileType ft, const std::string& name = "",
            const std::string& title = "", const std::string& path = "",
            const std::vector<std::string>& filter = {});

        ODK_NODISCARD static std::string toString(FileType ft);
        ODK_NODISCARD FileType getFileType() const;
        void setFiletype(const FileType ft);
        ODK_NODISCARD std::string getFilename() const;
        /**
         * The file name (stored as UTF-8) as a filesystem path, usable to open the file directly,
         * e.g. with std::ifstream, on all platforms and for all (Unicode) file names
         */
        ODK_NODISCARD std::filesystem::path getFilePath() const;
        void setTitle(const std::string& fl);
        ODK_NODISCARD std::string getTitle() const;
        void setFilename(const std::string& fl);
        ODK_NODISCARD  std::string getDefaultPath() const;
        void setDefaultPath(const std::string& path);
        ODK_NODISCARD  std::vector<std::string> getNameFilters() const;
        void setNameFilters(const std::vector<std::string>& filter);

        bool update(const odk::Property& value) override;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        FileType m_file_type;
        std::string m_filename;

        std::string m_title;
        std::string m_default_path;
        std::vector<std::string> m_filters;
        bool m_multi_select;
    };

    class StringProperty : public PropertyBase
    {
    public:
        StringProperty() = default;
        explicit StringProperty(const RawPropertyHolder& value);
        explicit StringProperty(std::string_view val);

        ODK_NODISCARD const std::string& getValue() const;
        void setValue(std::string_view str);

        bool update(const odk::Property& value) override;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        std::string m_value;
    };

    class EditableStringProperty : public StringProperty
    {
    public:
        explicit EditableStringProperty(const RawPropertyHolder& value);
        explicit EditableStringProperty(std::string_view val);

        void setRegEx(const std::string& regex);

        bool update(const odk::Property& value) override;

        void addOption(std::string_view val);
        void setArbitraryString(bool state);

        void clearOptions();

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        std::string m_regex_str;
        std::regex m_regex;
        std::vector<std::string> m_options;
        bool m_is_a_arbitrary_string;
    };

    class XmlStringProperty : public StringProperty
    {
    public:
        explicit XmlStringProperty(const RawPropertyHolder& value);
        explicit XmlStringProperty(const std::string& val);

        bool update(const odk::Property& value) override;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    };

    class EditableChannelIDProperty : public PropertyBase
    {
    public:
        explicit EditableChannelIDProperty(odk::ChannelID val = std::numeric_limits<odk::ChannelID>::max()) noexcept;

        ODK_NODISCARD odk::ChannelID getValue() const noexcept;
        void setValue(odk::ChannelID ch_id);

        ODK_NODISCARD bool isValid() const noexcept;

        bool update(const odk::Property& value) override;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::ChannelID m_value;
    };

    class EditableChannelIDListProperty : public PropertyBase
    {
    public:
        enum class ChannelType : uint8_t
        {
            ALL,
            SYNC,
            ASYNC,
        };

        explicit EditableChannelIDListProperty();

        ODK_NODISCARD odk::ChannelIDList getValue() const;
        void setValue(const odk::ChannelIDList& value);

        bool update(const odk::Property& value) override;

        void setChannelType(ChannelType type);
        void setMaxDimension(int max_dimensions);

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::ChannelIDList m_value;
        ChannelType m_filter_type;
        int m_filter_dimensions;
        uint32_t m_max_channels;
    };

    class BooleanProperty : public PropertyBase
    {
    public:
        explicit BooleanProperty(bool value) noexcept;
        explicit BooleanProperty(const RawPropertyHolder& value);

        ODK_NODISCARD bool getValue() const noexcept;
        void setValue(bool value);

        bool update(const odk::Property& value) override;

        void setEditable(bool editable);

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        bool m_value;
        bool m_editable;
    };

    class EditableBooleanProperty : public BooleanProperty
    {
    public:
        explicit EditableBooleanProperty(const RawPropertyHolder& value);
        explicit EditableBooleanProperty(bool value);
    };

    class RangeProperty : public PropertyBase
    {
    public:
        explicit RangeProperty(const RawPropertyHolder& value);
        explicit RangeProperty(const odk::Range& value);

        ODK_NODISCARD odk::Range getValue() const;
        void setValue(odk::Range value);

        bool update(const odk::Property& value) override;

        void addOption(const odk::Range& val);

        void clearOptions();

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::Range m_value;
        std::vector<odk::Range> m_options;
    };

    class SelectableProperty : public PropertyBase
    {
    public:
        explicit SelectableProperty(const RawPropertyHolder& value);
        explicit SelectableProperty(odk::Property);

        ODK_NODISCARD odk::Property getValue() const;
        void setValue(odk::Property);

        bool update(const odk::Property& value) override;

        void addOption(odk::Property);
        void clearOptions();

        ODK_NODISCARD std::uint32_t count() const;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::Property m_property;
        std::vector<odk::Property> m_options;
    };

    class StringListProperty : public PropertyBase
    {
    public:
        explicit StringListProperty() = default;

        ODK_NODISCARD odk::StringList getValue() const;
        void setValue(const odk::StringList& value);

        bool update(const odk::Property& value) override;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::StringList m_value;
    };

    /**
     * List of (x, y) points
     */
    class PointListProperty : public PropertyBase
    {
    public:
        PointListProperty() = default;
        explicit PointListProperty(const RawPropertyHolder& value);
        explicit PointListProperty(odk::PointList value);

        ODK_NODISCARD const odk::PointList& getValue() const noexcept;
        void setValue(const odk::PointList& value);

        /**
         * accepts point lists only, other value types are rejected and keep the current list
         */
        bool update(const odk::Property& value) override;

    protected:
        void doAddToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

    private:
        odk::PointList m_value;
    };

/*    class SelectableProperty : public PropertyBase
    {
    public:
        explicit SelectableProperty(odk::detail::ApiObjectPtr<odk::IfValue>);

        odk::detail::ApiObjectPtr<odk::IfValue> getValue() const;
        void setValue(odk::detail::ApiObjectPtr<odk::IfValue>);

        void addToTelegram(odk::UpdateConfigTelegram::ChannelConfig& telegram, const std::string& property_name) const override;

        bool update(const odk::Property& value) override;

        void addOption(const odk::detail::ApiObjectPtr<odk::IfValue>);
    private:
        odk::detail::ApiObjectPtr<odk::IfValue> m_value;
        std::vector< odk::detail::ApiObjectPtr<odk::IfValue>> m_options;
    }; */

}
}
