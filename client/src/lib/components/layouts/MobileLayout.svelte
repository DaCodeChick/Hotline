<script lang="ts">
  // Mobile layout - Stack with bottom navigation
  // ┌─────────────────────────┐
  // │ Header                  │
  // ├─────────────────────────┤
  // │                         │
  // │   Main Content          │
  // │   (Full screen)         │
  // │                         │
  // ├─────────────────────────┤
  // │ [💬][📁][📋][👤]        │ Bottom nav
  // └─────────────────────────┘
  
  let activeTab: 'chat' | 'files' | 'rooms' | 'profile' = 'chat';
</script>

<div class="h-screen flex flex-col bg-slate-900 text-white">
  <!-- Header -->
  <header class="bg-slate-800 border-b border-slate-700 px-4 py-3 flex items-center justify-between">
    <button class="p-2">☰</button>
    <h1 class="text-lg font-bold bg-gradient-to-r from-blue-400 to-purple-500 bg-clip-text text-transparent">
      Hotline
    </h1>
    <button class="p-2">⚙️</button>
  </header>

  <!-- Main Content -->
  <main class="flex-1 overflow-y-auto">
    {#if activeTab === 'chat'}
      <slot />
    {:else if activeTab === 'files'}
      <div class="p-4">
        <h2 class="text-xl font-semibold mb-4">Files</h2>
        <div class="space-y-3">
          <div class="flex items-center gap-3 p-3 bg-slate-800 rounded-lg">
            <span class="text-2xl">📄</span>
            <div class="flex-1">
              <div class="font-medium">document.pdf</div>
              <div class="text-sm text-slate-400">2.3 MB</div>
            </div>
          </div>
          <div class="flex items-center gap-3 p-3 bg-slate-800 rounded-lg">
            <span class="text-2xl">🖼️</span>
            <div class="flex-1">
              <div class="font-medium">image.png</div>
              <div class="text-sm text-slate-400">1.1 MB</div>
            </div>
          </div>
        </div>
      </div>
    {:else if activeTab === 'rooms'}
      <div class="p-4">
        <h2 class="text-xl font-semibold mb-4">Rooms</h2>
        <div class="space-y-2">
          <button class="w-full text-left p-3 bg-slate-800 rounded-lg hover:bg-slate-700">
            # general
          </button>
          <button class="w-full text-left p-3 bg-slate-800 rounded-lg hover:bg-slate-700">
            # development
          </button>
          <button class="w-full text-left p-3 bg-slate-800 rounded-lg hover:bg-slate-700">
            # random
          </button>
        </div>
      </div>
    {:else if activeTab === 'profile'}
      <div class="p-4">
        <h2 class="text-xl font-semibold mb-4">Profile</h2>
        <div class="flex flex-col items-center gap-4">
          <div class="w-24 h-24 rounded-full bg-gradient-to-r from-blue-500 to-purple-500"></div>
          <div class="text-center">
            <div class="text-xl font-semibold">Username</div>
            <div class="text-sm text-slate-400">Online</div>
          </div>
        </div>
      </div>
    {/if}
  </main>

  <!-- Bottom Navigation -->
  <nav class="bg-slate-800 border-t border-slate-700 px-4 py-2 flex justify-around">
    <button 
      class="flex flex-col items-center gap-1 p-2 rounded transition"
      class:text-blue-400={activeTab === 'chat'}
      class:text-slate-400={activeTab !== 'chat'}
      on:click={() => activeTab = 'chat'}
    >
      <span class="text-2xl">💬</span>
      <span class="text-xs">Chat</span>
    </button>
    
    <button 
      class="flex flex-col items-center gap-1 p-2 rounded transition"
      class:text-blue-400={activeTab === 'files'}
      class:text-slate-400={activeTab !== 'files'}
      on:click={() => activeTab = 'files'}
    >
      <span class="text-2xl">📁</span>
      <span class="text-xs">Files</span>
    </button>
    
    <button 
      class="flex flex-col items-center gap-1 p-2 rounded transition"
      class:text-blue-400={activeTab === 'rooms'}
      class:text-slate-400={activeTab !== 'rooms'}
      on:click={() => activeTab = 'rooms'}
    >
      <span class="text-2xl">📋</span>
      <span class="text-xs">Rooms</span>
    </button>
    
    <button 
      class="flex flex-col items-center gap-1 p-2 rounded transition"
      class:text-blue-400={activeTab === 'profile'}
      class:text-slate-400={activeTab !== 'profile'}
      on:click={() => activeTab = 'profile'}
    >
      <span class="text-2xl">👤</span>
      <span class="text-xs">Profile</span>
    </button>
  </nav>
</div>
