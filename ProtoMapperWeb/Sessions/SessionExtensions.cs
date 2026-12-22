using Microsoft.AspNetCore.Http;
using Newtonsoft.Json;

namespace ProtoMapperWeb.Sessions
{
    public static class SessionExtensions
    {
        public static void SetObject<T>(this ISession session, string key, T obj)
        {
            session.SetString(key, JsonConvert.SerializeObject(obj));
        }

        public static T? GetObject<T>(this ISession session, string key)
        {
            string? value = session.GetString(key);

            return (value == null) ? default : JsonConvert.DeserializeObject<T>(value);
        }

        public static void SetObject<T>(this ISession session, SessionKeys key, T obj)
        {
            session.SetObject(key.ToString(), obj);
        }

        public static T? GetObject<T>(this ISession session, SessionKeys key)
        {
            return session.GetObject<T>(key.ToString());
        }
    }
}
