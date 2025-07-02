
---

## 1. `usleep`

* **Prototype :** `int usleep(useconds_t microseconds);`

* **Description :** Suspend l’exécution du thread appelant pendant un nombre donné de microsecondes.

* **Exemple :**

  ```c
  usleep(500000); // dort 500 000 microsecondes = 0,5 seconde
  ```

* **Remarque :** Obsolète dans les normes POSIX récentes, remplacé par `nanosleep`.

---

## 2. `gettimeofday`

* **Prototype :** `int gettimeofday(struct timeval *tv, struct timezone *tz);`

* **Description :** Récupère l’heure courante (temps réel) avec une précision en microsecondes.

* **Structure utilisée :**

  ```c
  struct timeval {
      time_t      tv_sec;     // secondes depuis l'époque Unix
      suseconds_t tv_usec;    // microsecondes
  };
  ```

* **Exemple :**

  ```c
  struct timeval tv;
  gettimeofday(&tv, NULL);
  printf("Secondes : %ld, Microsecondes : %ld\n", tv.tv_sec, tv.tv_usec);
  ```

* **Remarque :** Obsolète au profit de `clock_gettime`.

---

## 3. `pthread_create`

* **Prototype :**

  ```c
  int pthread_create(
      pthread_t *thread,
      const pthread_attr_t *attr,
      void *(*start_routine)(void *),
      void *arg
  );
  ```

* **Description :** Crée un nouveau thread qui démarre son exécution dans la fonction `start_routine`.

* **Paramètres :**

  * `thread` → pointeur où sera stocké l’identifiant du thread créé.
  * `attr` → attributs du thread (souvent `NULL` pour les valeurs par défaut).
  * `start_routine` → fonction exécutée par le thread.
  * `arg` → argument passé à la fonction `start_routine`.

* **Exemple :**

  ```c
  void *my_function(void *arg) {
      printf("Thread running!\n");
      return NULL;
  }

  pthread_t t;
  pthread_create(&t, NULL, my_function, NULL);
  ```

---

## 4. `pthread_detach`

* **Prototype :** `int pthread_detach(pthread_t thread);`
* **Description :** Marque un thread comme détaché. Sa mémoire sera libérée automatiquement à la fin de son exécution, sans besoin de `pthread_join`.
* **Quand l’utiliser ?**

  * Quand on ne souhaite pas récupérer le résultat du thread.
* **Exemple :**

  ```c
  pthread_detach(t);
  ```

---

## 5. `pthread_join`

* **Prototype :**

  ```c
  int pthread_join(pthread_t thread, void **retval);
  ```

* **Description :**

  * Attend la fin d’un thread spécifique.
  * Permet de récupérer la valeur de retour du thread via `retval`.

* **Exemple :**

  ```c
  void *my_function(void *arg) {
      return "Hello from thread!";
  }

  pthread_t t;
  pthread_create(&t, NULL, my_function, NULL);

  void *res;
  pthread_join(t, &res);
  printf("%s\n", (char *)res);
  ```

---

## 6. `pthread_mutex_init`

* **Prototype :**

  ```c
  int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
  ```

* **Description :** Initialise un mutex (verrou) pour la synchronisation des threads.

* **Exemple :**

  ```c
  pthread_mutex_t my_mutex;
  pthread_mutex_init(&my_mutex, NULL);
  ```

---

## 7. `pthread_mutex_destroy`

* **Prototype :** `int pthread_mutex_destroy(pthread_mutex_t *mutex);`
* **Description :** Détruit un mutex initialisé. À faire quand on n’en a plus besoin.
* **Exemple :**

  ```c
  pthread_mutex_destroy(&my_mutex);
  ```

---

## 8. `pthread_mutex_lock`

* **Prototype :** `int pthread_mutex_lock(pthread_mutex_t *mutex);`
* **Description :** Prend le verrou sur le mutex. Si un autre thread le possède déjà, bloque jusqu’à ce qu’il se libère.
* **Exemple :**

  ```c
  pthread_mutex_lock(&my_mutex);
  ```

---

## 9. `pthread_mutex_unlock`

* **Prototype :** `int pthread_mutex_unlock(pthread_mutex_t *mutex);`
* **Description :** Libère le verrou sur le mutex pour permettre à d’autres threads de l’acquérir.
* **Exemple :**

  ```c
  pthread_mutex_unlock(&my_mutex);
  ```

---