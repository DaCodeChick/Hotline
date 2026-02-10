<script lang="ts">
  import { invoke } from "@tauri-apps/api/core";
  import { screenSize } from "./lib/stores/screenSize";
  import DesktopLayout from "./lib/components/layouts/DesktopLayout.svelte";
  import MobileLayout from "./lib/components/layouts/MobileLayout.svelte";

  // State for greeting test
  let name = "";
  let greetMsg = "";

  // State for Matrix login
  let homeserver = "https://matrix.org";
  let username = "";
  let password = "";
  let loginStatus = "";

  async function greet() {
    greetMsg = await invoke("greet", { name });
  }

  async function handleLogin() {
    try {
      loginStatus = "Logging in...";
      const result = await invoke("matrix_login", {
        homeserver,
        username,
        password,
      });
      loginStatus = result as string;
    } catch (error) {
      loginStatus = `Error: ${error}`;
    }
  }
</script>

<!-- Adaptive Layout: Renders Desktop or Mobile based on screen size -->
{#if $screenSize === 'desktop' || $screenSize === 'tablet'}
  <DesktopLayout>
    <!-- Main Content for Desktop -->
    <div class="flex flex-col h-full">
      <!-- Chat header -->
      <div class="px-6 py-4 border-b border-slate-700">
        <h2 class="text-xl font-semibold"># general</h2>
        <p class="text-sm text-slate-400">Welcome to Hotline Connect 2.0</p>
      </div>

      <!-- Messages area -->
      <div class="flex-1 overflow-y-auto p-6 space-y-6">
        <!-- Test Section -->
        <div class="max-w-2xl mx-auto space-y-6">
          <div class="text-center mb-8">
            <h1 class="text-4xl font-bold mb-3 bg-gradient-to-r from-blue-400 to-purple-500 bg-clip-text text-transparent">
              Hotline Connect 2.0
            </h1>
            <p class="text-slate-400">
              Privacy-first decentralized communication
            </p>
            <p class="text-sm text-slate-500 mt-2">
              Desktop View • Built with Svelte + Tauri + Matrix
            </p>
          </div>

          <!-- Greeting Test -->
          <div class="bg-slate-800/50 backdrop-blur rounded-lg p-6 shadow-xl">
            <h3 class="text-xl font-semibold mb-4">Test Connection</h3>
            <div class="space-y-4">
              <input
                class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                placeholder="Enter a name..."
                bind:value={name}
              />
              <button
                class="w-full px-4 py-2 bg-blue-600 hover:bg-blue-700 rounded-lg font-semibold transition"
                on:click={greet}
              >
                Greet
              </button>
              {#if greetMsg}
                <p class="text-center text-green-400">{greetMsg}</p>
              {/if}
            </div>
          </div>

          <!-- Matrix Login -->
          <div class="bg-slate-800/50 backdrop-blur rounded-lg p-6 shadow-xl">
            <h3 class="text-xl font-semibold mb-4">Matrix Login</h3>
            <div class="space-y-4">
              <div>
                <label class="block text-sm font-medium mb-2">Homeserver URL</label>
                <input
                  class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                  placeholder="https://matrix.org"
                  bind:value={homeserver}
                />
              </div>
              <div>
                <label class="block text-sm font-medium mb-2">Username</label>
                <input
                  class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                  placeholder="@username:matrix.org"
                  bind:value={username}
                />
              </div>
              <div>
                <label class="block text-sm font-medium mb-2">Password</label>
                <input
                  type="password"
                  class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                  placeholder="Enter password"
                  bind:value={password}
                />
              </div>
              <button
                class="w-full px-4 py-2 bg-purple-600 hover:bg-purple-700 rounded-lg font-semibold transition"
                on:click={handleLogin}
              >
                Login to Matrix
              </button>
              {#if loginStatus}
                <p class="text-center" class:text-red-400={loginStatus.includes("Error")} class:text-green-400={!loginStatus.includes("Error")}>
                  {loginStatus}
                </p>
              {/if}
            </div>
          </div>
        </div>
      </div>

      <!-- Message input -->
      <div class="px-6 py-4 border-t border-slate-700">
        <div class="flex gap-3">
          <input
            class="flex-1 px-4 py-2 bg-slate-800 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
            placeholder="Type a message..."
          />
          <button class="px-6 py-2 bg-blue-600 hover:bg-blue-700 rounded-lg font-semibold transition">
            Send
          </button>
        </div>
      </div>
    </div>
  </DesktopLayout>
{:else}
  <MobileLayout>
    <!-- Main Content for Mobile -->
    <div class="flex flex-col h-full p-4 space-y-4">
      <div class="text-center mb-4">
        <h2 class="text-2xl font-bold mb-2 bg-gradient-to-r from-blue-400 to-purple-500 bg-clip-text text-transparent">
          Hotline Connect 2.0
        </h2>
        <p class="text-sm text-slate-400">Mobile View</p>
      </div>

      <!-- Greeting Test (Mobile) -->
      <div class="bg-slate-800 rounded-lg p-4">
        <h3 class="font-semibold mb-3">Test Connection</h3>
        <div class="space-y-3">
          <input
            class="w-full px-3 py-2 bg-slate-700 rounded-lg"
            placeholder="Enter a name..."
            bind:value={name}
          />
          <button
            class="w-full px-3 py-2 bg-blue-600 rounded-lg font-semibold"
            on:click={greet}
          >
            Greet
          </button>
          {#if greetMsg}
            <p class="text-center text-green-400 text-sm">{greetMsg}</p>
          {/if}
        </div>
      </div>

      <!-- Matrix Login (Mobile) -->
      <div class="bg-slate-800 rounded-lg p-4">
        <h3 class="font-semibold mb-3">Matrix Login</h3>
        <div class="space-y-3">
          <input
            class="w-full px-3 py-2 bg-slate-700 rounded-lg text-sm"
            placeholder="Homeserver"
            bind:value={homeserver}
          />
          <input
            class="w-full px-3 py-2 bg-slate-700 rounded-lg text-sm"
            placeholder="Username"
            bind:value={username}
          />
          <input
            type="password"
            class="w-full px-3 py-2 bg-slate-700 rounded-lg text-sm"
            placeholder="Password"
            bind:value={password}
          />
          <button
            class="w-full px-3 py-2 bg-purple-600 rounded-lg font-semibold"
            on:click={handleLogin}
          >
            Login
          </button>
          {#if loginStatus}
            <p class="text-center text-sm" class:text-red-400={loginStatus.includes("Error")} class:text-green-400={!loginStatus.includes("Error")}>
              {loginStatus}
            </p>
          {/if}
        </div>
      </div>
    </div>
  </MobileLayout>
{/if}

<style>
  :global(body) {
    margin: 0;
    padding: 0;
    overflow: hidden;
  }
</style>
