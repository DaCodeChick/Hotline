import { useState } from "react";
import { invoke } from "@tauri-apps/api/core";

function App() {
  const [greetMsg, setGreetMsg] = useState("");
  const [name, setName] = useState("");
  
  const [homeserver, setHomeserver] = useState("https://matrix.org");
  const [username, setUsername] = useState("");
  const [password, setPassword] = useState("");
  const [loginStatus, setLoginStatus] = useState("");

  async function greet() {
    setGreetMsg(await invoke("greet", { name }));
  }

  async function handleLogin() {
    try {
      setLoginStatus("Logging in...");
      const result = await invoke("matrix_login", {
        homeserver,
        username,
        password,
      });
      setLoginStatus(result as string);
    } catch (error) {
      setLoginStatus(`Error: ${error}`);
    }
  }

  return (
    <div className="min-h-screen bg-gradient-to-br from-slate-900 to-slate-800 text-white">
      <div className="container mx-auto px-4 py-8">
        <div className="text-center mb-12">
          <h1 className="text-5xl font-bold mb-4 bg-gradient-to-r from-blue-400 to-purple-500 bg-clip-text text-transparent">
            Hotline Connect 2.0
          </h1>
          <p className="text-slate-400 text-lg">
            Privacy-first decentralized communication
          </p>
        </div>

        {/* Test Greeting Section */}
        <div className="max-w-md mx-auto mb-8 bg-slate-800/50 backdrop-blur rounded-lg p-6 shadow-xl">
          <h2 className="text-2xl font-semibold mb-4">Test Connection</h2>
          <div className="space-y-4">
            <input
              className="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
              placeholder="Enter a name..."
              value={name}
              onChange={(e) => setName(e.currentTarget.value)}
            />
            <button
              className="w-full px-4 py-2 bg-blue-600 hover:bg-blue-700 rounded-lg font-semibold transition"
              onClick={greet}
            >
              Greet
            </button>
            {greetMsg && (
              <p className="text-center text-green-400">{greetMsg}</p>
            )}
          </div>
        </div>

        {/* Matrix Login Section */}
        <div className="max-w-md mx-auto bg-slate-800/50 backdrop-blur rounded-lg p-6 shadow-xl">
          <h2 className="text-2xl font-semibold mb-4">Matrix Login</h2>
          <div className="space-y-4">
            <div>
              <label className="block text-sm font-medium mb-2">
                Homeserver URL
              </label>
              <input
                className="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                placeholder="https://matrix.org"
                value={homeserver}
                onChange={(e) => setHomeserver(e.currentTarget.value)}
              />
            </div>
            <div>
              <label className="block text-sm font-medium mb-2">
                Username
              </label>
              <input
                className="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                placeholder="@username:matrix.org"
                value={username}
                onChange={(e) => setUsername(e.currentTarget.value)}
              />
            </div>
            <div>
              <label className="block text-sm font-medium mb-2">
                Password
              </label>
              <input
                type="password"
                className="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                placeholder="Enter password"
                value={password}
                onChange={(e) => setPassword(e.currentTarget.value)}
              />
            </div>
            <button
              className="w-full px-4 py-2 bg-purple-600 hover:bg-purple-700 rounded-lg font-semibold transition"
              onClick={handleLogin}
            >
              Login to Matrix
            </button>
            {loginStatus && (
              <p className={`text-center ${loginStatus.includes("Error") ? "text-red-400" : "text-green-400"}`}>
                {loginStatus}
              </p>
            )}
          </div>
        </div>

        <div className="text-center mt-12 text-slate-500 text-sm">
          <p>Phase 0: Foundation - Week 1</p>
          <p>Built with Tauri, React, and Matrix</p>
        </div>
      </div>
    </div>
  );
}

export default App;
