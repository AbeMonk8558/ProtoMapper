using Newtonsoft.Json;
using Pmapper.External;
using System.Collections;
using System.IO;
using System.Text.Json.Serialization;
using System.Text.RegularExpressions;

namespace ProtoMapperWeb.Objects
{
    public enum GeometryType
    {
        Point,
        LineString,
        Polygon,
        MultiPoint,
        MultiLineString,
        MultiPolygon
    }

    public abstract class GeoJsonGeometry
    {
        private readonly string _type;
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Type)]
        public GeometryType Type { get => Enum.Parse<GeometryType>(_type); }

        protected IEnumerable? _coordinates;
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Coordinates)]
        public IEnumerable? Coordinates { get => _coordinates; }

        public GeoJsonGeometry(Type derivedType)
        {
            /*Initializes the Type property to the name of the derived GeoJson class excluding the "GeoJson" in front.
              Explicit catpure means that only named groups will be captured in the match's "Groups" property.
              Named groups are defined: (?<[name]>[content]) where "[]" denotes a placeholder.*/
            Match match = Regex.Match(derivedType.Name, @"^(GeoJson)(?<type>.*)$", RegexOptions.ExplicitCapture);
            _type = match.Groups["type"].Value;
        }
    }

    public class GeoJsonPolygon : GeoJsonGeometry
    {
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Coordinates)]
        public new IEnumerable<IEnumerable<ExtPoint>>? Coordinates
        {
            get => (IEnumerable<IEnumerable<ExtPoint>>?)_coordinates;
            set => _coordinates = value;
        }

        public GeoJsonPolygon() : base(typeof(GeoJsonPolygon)) { }

        public GeoJsonPolygon(IEnumerable<IEnumerable<ExtPoint>> coordinates) : this()
        {
            Coordinates = coordinates;
        }
    }

    public class GeoJsonMultiPolygon : GeoJsonGeometry
    {
        [JsonPropertyOrder((int)GeoJsonPropertyOrders.Coordinates)]
        public new IEnumerable<IEnumerable<IEnumerable<ExtPoint>>>? Coordinates
        {
            get => (IEnumerable<IEnumerable<IEnumerable<ExtPoint>>>?)_coordinates;
            set => _coordinates = value;
        }

        public GeoJsonMultiPolygon() : base(typeof(GeoJsonMultiPolygon)) { }

        public GeoJsonMultiPolygon(IEnumerable<IEnumerable<IEnumerable<ExtPoint>>> coordinates) : this()
        {
            Coordinates = coordinates;
        }
    }
}
