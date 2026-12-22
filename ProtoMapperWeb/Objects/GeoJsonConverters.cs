using Newtonsoft.Json;
using Pmapper.External;

namespace ProtoMapperWeb.Objects
{
    /* Look here for reference:
      https://github.com/JamesNK/Newtonsoft.Json/blob/master/Src/Newtonsoft.Json/Converters/StringEnumConverter.cs#L132 */
    public class GeoJsonFeaturePropertiesConverter : JsonConverter
    {
        public override bool CanConvert(Type objectType) => objectType == typeof(GeoJsonFeatureProperties);

        public override object? ReadJson(JsonReader reader, Type objectType, object? existingValue, JsonSerializer serializer)
        {
            if (reader.TokenType != JsonToken.StartObject)
                throw new JsonSerializationException($"There must be a JSON object to deserialize a {nameof(GeoJsonFeatureProperties)} object.");

            throw new NotImplementedException();
        }

        public override void WriteJson(JsonWriter writer, object? value, JsonSerializer serializer)
        {
            if (value is null)
            {
                writer.WriteNull();
                return;
            }

            if (value is GeoJsonFeatureProperties properties)
            {
                writer.WriteStartObject();

                foreach (GeoJsonFeatureProperty property in properties.Collection)
                {
                    writer.WritePropertyName(property.Name);
                    writer.WriteValue(property.Value);
                }

                writer.WriteEndObject();

                return;
            }

            throw new JsonSerializationException($"The object being serialized must be an instance of {nameof(GeoJsonFeatureCollection)}.");
        }
    }

    public class ExtPointArrayConverter : JsonConverter
    {
        public override bool CanConvert(Type objectType) => objectType == typeof(ExtPoint);

        public override object? ReadJson(JsonReader reader, Type objectType, object? existingValue, JsonSerializer serializer)
        {
            throw new NotImplementedException();
        }

        public override void WriteJson(JsonWriter writer, object? value, JsonSerializer serializer)
        {
            if (value is null)
            {
                writer.WriteNull();
                return;
            }

            if (value is ExtPoint point)
            {
                writer.WriteStartArray();
                writer.WriteValue(point.X);
                writer.WriteValue(point.Y);
                writer.WriteEndArray();

                return;
            }

            throw new JsonSerializationException($"The object being serialized must be an instance of {nameof(ExtPoint)}.");
        }
    }
}
