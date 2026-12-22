using System.Text;

namespace ProtoMapperWeb.Functionality
{
    public enum HtmlLocation
    {
        OpeningTag,
        Attribute,
        InnerText
    }

    public class HtmlBuilder
    {
        public string HtmlString { get => _html.ToString(); }

        private StringBuilder _html = new();
        private HtmlLocation _location = HtmlLocation.InnerText;
        private Stack<string> _tagHierarchy = new();

        public void AddOpeningTag(string name)
        {
            AssertLocation(HtmlLocation.InnerText);

            _html.Append($"<{name}");
            _tagHierarchy.Push(name);

            _location = HtmlLocation.OpeningTag;
        }

        public void EndOpeningTag(bool requiresClosingTag = true)
        {
            AssertLocation(HtmlLocation.OpeningTag);

            if (requiresClosingTag)
            {
                _html.Append(">");
            }
            else
            {
                _html.Append(" />");
                _tagHierarchy.Pop();
            }

            _location = HtmlLocation.InnerText;
        }

        public void AddClosingTag()
        {
            AssertLocation(HtmlLocation.InnerText);
            if (_tagHierarchy.Count < 1)
                throw new InvalidOperationException("A closing tag cannot be added where there is no opening tag");

            _html.Append($"</{_tagHierarchy.Pop()}>");
        }

        public void AddAttribute(string name, string value)
        {
            AssertLocation(HtmlLocation.OpeningTag);

            _html.Append($" {name}=\"{value}\"");
        }

        public void AddAttribute(string name, object value)
        {
            if (value == null)
                throw new ArgumentNullException(nameof(value));

            AddAttribute(name, value.ToString()!);
        }

        public void AddAttribute(string name)
        {
            AssertLocation(HtmlLocation.OpeningTag);

            _html.Append($" {name}=\"");

            _location = HtmlLocation.Attribute;
        }

        public void EndAttribute()
        {
            AssertLocation(HtmlLocation.Attribute);

            _html.Append("\"");

            _location = HtmlLocation.OpeningTag;
        }

        public void AddTextSafe(string text)
        {
            if (_location == HtmlLocation.OpeningTag ||
                (_location == HtmlLocation.Attribute && text.Contains('"')) ||
                (_location == HtmlLocation.InnerText && text.IndexOfAny(new char[] { '<', '>' }) != -1))
            {
                throw new InvalidOperationException("Attempted to add free text that has HTML format implications."); 
            }

            AddText(text);
        }

        public void AddText(string text)
        {
            AssertNotLocation(HtmlLocation.OpeningTag);

            _html.Append(text);
        }

        private void AssertLocation(HtmlLocation expectedLocation)
        {
            if (expectedLocation != _location)
                throw new InvalidOperationException(@$"The requested HTML operation is not valid in
                    the location: {_location}. The expected location is {expectedLocation}.");
        }

        private void AssertNotLocation(HtmlLocation invalidLocation)
        {
            if (invalidLocation == _location)
                throw new InvalidOperationException(@$"The requested HTML operation is not valid in
                    the location: {_location}. Use in another location.");
        }
    }
}
