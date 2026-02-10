<script lang="ts">
  // Desktop layout - Three column (Classic Hotline style)
  // ┌──────────┬──────────────────────┬───────────────┐
  // │          │                      │               │
  // │ Sidebar  │   Main Content       │  Right Panel  │
  // │          │                      │               │
  // └──────────┴──────────────────────┴───────────────┘
</script>

<div class="h-screen grid grid-cols-[250px_1fr_300px] bg-slate-900 text-white">
  <!-- Left Sidebar -->
  <aside class="bg-slate-800 border-r border-slate-700 flex flex-col">
    <div class="p-4 border-b border-slate-700">
      <h1 class="text-xl font-bold bg-gradient-to-r from-blue-400 to-purple-500 bg-clip-text text-transparent">
        Hotline Connect
      </h1>
    </div>
    
    <nav class="flex-1 overflow-y-auto p-4">
      <div class="space-y-2">
        <div class="text-sm font-semibold text-slate-400 uppercase">Servers</div>
        <button class="w-full text-left px-3 py-2 rounded hover:bg-slate-700 transition">
          🏠 Home
        </button>
        <button class="w-full text-left px-3 py-2 rounded hover:bg-slate-700 transition">
          💼 Work
        </button>
      </div>
      
      <div class="mt-6 space-y-2">
        <div class="text-sm font-semibold text-slate-400 uppercase">Rooms</div>
        <button class="w-full text-left px-3 py-2 rounded hover:bg-slate-700 transition">
          # general
        </button>
        <button class="w-full text-left px-3 py-2 rounded hover:bg-slate-700 transition">
          # development
        </button>
      </div>
    </nav>
    
    <!-- User info at bottom -->
    <div class="p-4 border-t border-slate-700">
      <div class="flex items-center gap-3">
        <div class="w-8 h-8 rounded-full bg-gradient-to-r from-blue-500 to-purple-500"></div>
        <div class="flex-1 min-w-0">
          <div class="text-sm font-medium truncate">User</div>
          <div class="text-xs text-slate-400">Online</div>
        </div>
        <button class="p-1 hover:bg-slate-700 rounded">⚙️</button>
      </div>
    </div>
  </aside>

  <!-- Main Content Area -->
  <main class="flex flex-col">
    <slot />
  </main>

  <!-- Right Panel -->
  <aside class="bg-slate-800 border-l border-slate-700 flex flex-col">
    <div class="p-4 border-b border-slate-700">
      <h2 class="font-semibold">Members</h2>
    </div>
    
    <div class="flex-1 overflow-y-auto p-4">
      <div class="space-y-3">
        <div class="flex items-center gap-3">
          <div class="w-8 h-8 rounded-full bg-green-500"></div>
          <div>
            <div class="text-sm font-medium">Alice</div>
            <div class="text-xs text-slate-400">Online</div>
          </div>
        </div>
        <div class="flex items-center gap-3">
          <div class="w-8 h-8 rounded-full bg-yellow-500"></div>
          <div>
            <div class="text-sm font-medium">Bob</div>
            <div class="text-xs text-slate-400">Away</div>
          </div>
        </div>
      </div>
    </div>
    
    <div class="p-4 border-t border-slate-700">
      <h3 class="text-sm font-semibold mb-3">Files</h3>
      <div class="space-y-2 text-sm">
        <div class="flex items-center gap-2 p-2 rounded hover:bg-slate-700 cursor-pointer">
          <span>📄</span>
          <span class="truncate">document.pdf</span>
        </div>
        <div class="flex items-center gap-2 p-2 rounded hover:bg-slate-700 cursor-pointer">
          <span>🖼️</span>
          <span class="truncate">image.png</span>
        </div>
      </div>
    </div>
  </aside>
</div>
