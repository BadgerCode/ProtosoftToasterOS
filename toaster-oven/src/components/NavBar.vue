<script setup lang="ts">
import { ref, watch, onMounted, onBeforeUnmount } from 'vue'
import { RouterLink, useRoute } from 'vue-router'
import ToasterLogo from '@/components/ToasterLogo.vue'
import { hasUndownloadedChanges } from '@/state/config-download'

const links = [
  { to: '/', label: 'Home', exact: true, showChanges: false },
  { to: '/configure', label: 'Configure', exact: false, showChanges: true },
  { to: '/guides', label: 'Guides', exact: false, showChanges: false },
]

const menuOpen = ref(false)
const route = useRoute()

// Close the mobile menu whenever the user navigates.
watch(
  () => route.fullPath,
  () => {
    menuOpen.value = false
  },
)

function onKeydown(e: KeyboardEvent) {
  if (e.key === 'Escape') menuOpen.value = false
}
onMounted(() => window.addEventListener('keydown', onKeydown))
onBeforeUnmount(() => window.removeEventListener('keydown', onKeydown))
</script>

<template>
  <header class="sticky top-0 z-20 border-b border-border bg-page/85 backdrop-blur">
    <nav class="mx-auto flex h-14 max-w-6xl items-center gap-4 px-4 sm:gap-8 sm:px-6">
      <RouterLink to="/" class="flex min-w-0 items-center gap-2.5 rounded-md">
        <ToasterLogo />
        <span class="display-title text-xl whitespace-nowrap [text-shadow:none]">Toaster Oven</span>
      </RouterLink>

      <!-- Desktop links -->
      <ul class="hidden items-center gap-1 sm:flex">
        <li v-for="link in links" :key="link.to">
          <RouterLink
            :to="link.to"
            class="relative rounded-md px-3 py-1.5 text-sm font-semibold text-slate-300 transition-colors hover:bg-accent-muted hover:text-white"
            :exact-active-class="link.exact ? '!bg-accent-muted !text-white' : ''"
            :active-class="link.exact ? '' : '!bg-accent-muted !text-white'"
          >
            {{ link.label }}
            <span
              v-if="link.showChanges && hasUndownloadedChanges"
              class="absolute -top-0.5 -right-0.5 size-2.5 rounded-full bg-gold-400 ring-2 ring-page"
              title="Config has changed since last download"
            />
          </RouterLink>
        </li>
      </ul>

      <!-- Mobile menu button -->
      <button
        type="button"
        class="relative ml-auto inline-flex size-10 shrink-0 items-center justify-center rounded-md text-slate-300 transition-colors hover:bg-accent-muted hover:text-white sm:hidden"
        :aria-expanded="menuOpen"
        aria-controls="mobile-nav"
        :aria-label="menuOpen ? 'Close menu' : 'Open menu'"
        @click="menuOpen = !menuOpen"
      >
        <svg
          class="size-6"
          viewBox="0 0 24 24"
          fill="none"
          stroke="currentColor"
          stroke-width="2"
          stroke-linecap="round"
          aria-hidden="true"
        >
          <template v-if="menuOpen">
            <path d="M6 6l12 12M18 6L6 18" />
          </template>
          <template v-else>
            <path d="M4 7h16M4 12h16M4 17h16" />
          </template>
        </svg>
        <span
          v-if="!menuOpen && hasUndownloadedChanges"
          class="absolute top-1.5 right-1.5 size-2.5 rounded-full bg-gold-400 ring-2 ring-page"
          title="Config has changed since last download"
        />
      </button>
    </nav>

    <!-- Mobile menu panel -->
    <div v-show="menuOpen" id="mobile-nav" class="border-t border-border sm:hidden">
      <ul class="flex flex-col gap-1 px-4 py-3">
        <li v-for="link in links" :key="link.to">
          <RouterLink
            :to="link.to"
            class="flex items-center justify-between rounded-md px-3 py-2.5 text-base font-semibold text-slate-300 transition-colors hover:bg-accent-muted hover:text-white"
            :exact-active-class="link.exact ? '!bg-accent-muted !text-white' : ''"
            :active-class="link.exact ? '' : '!bg-accent-muted !text-white'"
          >
            {{ link.label }}
            <span
              v-if="link.showChanges && hasUndownloadedChanges"
              class="size-2.5 rounded-full bg-gold-400"
              title="Config has changed since last download"
            />
          </RouterLink>
        </li>
      </ul>
    </div>
  </header>
</template>
