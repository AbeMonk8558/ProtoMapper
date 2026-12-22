using Newtonsoft.Json;
using Newtonsoft.Json.Converters;
using Newtonsoft.Json.Serialization;
using Pmapper.External;
using System.Collections.Immutable;
using System.Collections.ObjectModel;
using System.Globalization;
using System.Runtime.CompilerServices;
using System.Security.Policy;
using System.Text;
using System.Text.Json.Serialization;
using System.Text.RegularExpressions;

namespace ProtoMapperWeb.Objects
{
    public enum GeoJsonPropertyOrders
    {
        // All
        Type = 1,

        // Feature
        Properties = 2,
        Id = 3,
        Geometry = 4,

        // FeatureCollection
        Bbox = 2,
        Features = 3,

        // Geometry
        Coordinates = 2
    }

    public abstract class GeoJsonBase
    {
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Type)]

        public string Type { get; private set; }

        public GeoJsonBase(Type derivedType) 
        {
            /*Initializes the Type property to the name of the derived GeoJson class excluding the "GeoJson" in front.
              Explicit catpure means that only named groups will be captured in the match's "Groups" property.
              Named groups are defined: (?<[name]>[content]) where "[]" denotes a placeholder.*/
            Match match = Regex.Match(derivedType.Name, @"^(GeoJson)(?<type>.*)$", RegexOptions.ExplicitCapture);
            Type = match.Groups["type"].Value;
        }
    }

    public class GeoJsonFeature : GeoJsonBase
    {
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Properties)]
        public GeoJsonFeatureProperties? Properties { get; set; }

        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Id)]
        public int? Id { get; set; }

        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Geometry)]
        public GeoJsonGeometry? Geometry { get; set; }

        public GeoJsonFeature() : base(typeof(GeoJsonFeature)) { }

        public GeoJsonFeature(GeoJsonGeometry geometry) : this()
        {
            Geometry = geometry;
        }
    }

    public class GeoJsonFeatureCollection : GeoJsonBase
    {
        private int[] _bBox = new int[4];
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Bbox)]
        public int[] BBox 
        { 
            get => _bBox; 
            set 
            {
                if (value.Length != 4)
                    throw new ArgumentException("The BBox field must be an array of length 4.");

                _bBox = value;
            } 
        }

        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Features)]
        private readonly List<GeoJsonFeature> _features;
        public ReadOnlyCollection<GeoJsonFeature> Features { get => _features.AsReadOnly(); }

        public GeoJsonFeatureCollection() : base(typeof(GeoJsonFeatureCollection)) 
        { 
            _features = new List<GeoJsonFeature>();
        }

        public void AddFeature(GeoJsonFeature feature) => _features.Add(feature);

        public void AddFeatures(IEnumerable<GeoJsonFeature> features) => _features.AddRange(features);

        public GeoJsonFeature GetFeatureAt(int idx) => _features[idx];

        public GeoJsonFeature? GetFeatureById(int id) => _features.FirstOrDefault((feature) => feature.Id == id);

        public string Serialize(bool useIndents = false)
        {
            JsonSerializerSettings settings = new()
            {
                NullValueHandling = NullValueHandling.Ignore, // Null properties will not be included
                Formatting = useIndents ? Formatting.Indented : Formatting.None,
                ContractResolver = new CamelCasePropertyNamesContractResolver() // GeoJson uses camelCase, not PascalCase property names
            };
            settings.Converters.Add(new StringEnumConverter()); // Enums will be serialized as strings, not numerals
            settings.Converters.Add(new GeoJsonFeaturePropertiesConverter()); // GeoJsonFeatureProperties will be serialized correctly
            settings.Converters.Add(new ExtPointArrayConverter()); // ExtPoints will be serialized as arrays, not objects with x and y

            return JsonConvert.SerializeObject(this, settings);
        }
    }

    public struct GeoJsonFeatureProperty
    {
        public string Name { get; set; }
        public string Value { get; set; }

        public GeoJsonFeatureProperty(string name, string value)
        {
            Name = name;
            Value = value;
        }
    }

    public class GeoJsonFeatureProperties
    {
        // TODO: Optimize this with a HashSet
        private readonly List<GeoJsonFeatureProperty> _collection = new();
        public ReadOnlyCollection<GeoJsonFeatureProperty> Collection { get => _collection.AsReadOnly(); }

        public GeoJsonFeatureProperties() { }

        public void AddProperty(string name, string value)
        {
            if (_collection.FindIndex(property => property.Name == name) != -1)
                throw new InvalidOperationException($"There is already a property containing {name} as its key.");

            _collection.Add(new GeoJsonFeatureProperty(name, value));
        }

        public void AddProperties(IEnumerable<ValueTuple<string, string>> properties)
        {
            foreach (ValueTuple<string, string> property in properties)
                AddProperty(property.Item1, property.Item2);
        }

        public void RemoveProperty(string name)
        {
            int idx = _collection.FindIndex(property => property.Name == name);

            if (idx == -1)
                throw new InvalidOperationException($"There is no property containing {name} as its key.");

            _collection.RemoveAt(idx);
        }
    }
}
