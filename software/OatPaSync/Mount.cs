using System.IO;
using System.Net.Http;
using System.Xml.Linq;
using Newtonsoft.Json.Linq;

namespace OatPaSync;

internal interface IMount {
    Task Check(CancellationToken token);
    Task<bool> Moving(CancellationToken token);
    Task Command(string command, CancellationToken token);
}

internal sealed class Alpaca : IMount {
    static readonly HttpClient http = new(new HttpClientHandler { UseProxy=false, AllowAutoRedirect=false }) {
        BaseAddress = new Uri("http://127.0.0.1:11111/api/v1/telescope/0/"),
        Timeout = TimeSpan.FromSeconds(2)
    };
    static int transaction;
    async Task<JToken?> Call(string endpoint, CancellationToken token, string? command=null) {
        var id = Interlocked.Increment(ref transaction).ToString();
        using var request = command == null
            ? new HttpRequestMessage(HttpMethod.Get, endpoint+"?ClientID=54321&ClientTransactionID="+id)
            : new HttpRequestMessage(HttpMethod.Put, endpoint) {
                Content = new FormUrlEncodedContent(new Dictionary<string,string> {
                    ["ClientID"]="54321", ["ClientTransactionID"]=id,
                    ["Action"]="Serial:PassThroughCommand", ["Parameters"]=command
                })
            };
        using var response=await http.SendAsync(request,token);
        response.EnsureSuccessStatusCode();
        var json=JObject.Parse(await response.Content.ReadAsStringAsync(token));
        if ((int?)json["ErrorNumber"] != 0)
            throw new IOException($"Alpaca {endpoint}: {json["ErrorMessage"]}");
        return json["Value"];
    }
    internal static void CheckSettings(XDocument doc) {
        var flags=doc.Root!.Elements("Setting").ToDictionary(e=>(string)e.Attribute("Key")!,e=>(string?)e.Attribute("Value"));
        if (flags.GetValueOrDefault("MonitorNinaPA")!="False" || flags.GetValueOrDefault("MonitorSharpCapPA")!="False")
            throw new InvalidOperationException("Turn off OATControl > App Settings > Monitor N.I.N.A. for TPPA and SharpCap monitoring, save and restart OATControl.");
        if (flags.GetValueOrDefault("InvertALTCorrections")!="True" || flags.GetValueOrDefault("InvertAZCorrections")!="True")
            throw new InvalidOperationException("The calibrated ALT/AZ direction settings changed. Review before use.");
    }
    public async Task Check(CancellationToken token) {
        CheckSettings(XDocument.Load(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),"OpenAstroTracker","OATControl.Settings")));
        if ((bool?)await Call("connected",token)!=true ||
            !string.Equals((string?)await Call("description",token),"OpenAstroTracker Telescope",StringComparison.OrdinalIgnoreCase) ||
            (bool?)await Call("atpark",token)!=false || (bool?)await Call("slewing",token)!=false)
            throw new IOException("Expected a connected, unparked, stationary OpenAstroTracker at Alpaca telescope 0.");
        if (!((string?)await Call("action",token,":XGM#,#"))?.Split(',').Contains("AUTO_AZ_ALT") ?? true)
            throw new IOException("Mount did not report AUTO_AZ_ALT.");
    }
    public Task Command(string command,CancellationToken token)=>Call("action",token,command);
    public async Task<bool> Moving(CancellationToken token)=>Parse((string?)await Call("action",token,":GX#,#"));
    internal static bool Parse(string? status) {
        var fields=status?.Split(',');
        if(fields==null || fields.Length<6 || fields[1].Length<5 || fields[0]!="Tracking" ||
           !fields[1].StartsWith("--T",StringComparison.Ordinal))
            throw new IOException("Invalid status or tracking interrupted: "+status);
        return fields[1][3]!='-' || fields[1][4]!='-';
    }
}
