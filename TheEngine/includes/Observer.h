#pragma once
#include <algorithm>
#include <list>

namespace homer {
	/// <summary>
	/// Patron Observer : interface à implémenter pour recevoir la notification d'un événement portant une valeur de type T.
	/// </summary>
	template<typename T>
	class Observer {
	public:
		virtual ~Observer() = default;
		virtual void OnNotify(const T& value) = 0;
	};

	/// <summary>
	/// Sujet (équivalent d'une « Action » en C#) auquel des Observer peuvent s'enregistrer.
	/// Le sujet ne possède pas les observateurs : il ne fait jamais de delete.
	/// </summary>
	template<typename T>
	class Subject {
	public:
		void AddListener(Observer<T>* observer) {
			if (observer != nullptr) {
				m_observers.push_back(observer);
			}
		}

		void RemoveListener(Observer<T>* observer) {
			m_observers.remove(observer);
		}

		void Invoke(const T& value) {
			// Copie : un observateur peut se retirer pendant la notification
			const std::list<Observer<T>*> observers = m_observers;
			for (Observer<T>* observer : observers) {
				if (std::find(m_observers.begin(), m_observers.end(), observer) != m_observers.end()) {
					observer->OnNotify(value);
				}
			}
		}

	private:
		std::list<Observer<T>*> m_observers;
	};
}
